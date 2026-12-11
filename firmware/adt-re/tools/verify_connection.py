#!/usr/bin/env python3
"""Compare readable connection recovery with original 8051 execution.

The comparison covers the full caller, its address helpers, and controller
availability predicate. Unrecovered operations use identical explicit hooks
at their original call boundaries. All XDATA bytes, writes, hook order and R7
return values are compared. Compiler register/IDATA scratch is not exposed.
"""
from __future__ import annotations

import ctypes
import hashlib
import json
from pathlib import Path
import random
import shutil
import subprocess
import sys
import tempfile

from verify_configuration import ConfigurationOracle

ROOT = Path(__file__).resolve().parents[1]
REPO = ROOT.parents[1]


class RecoveryState:
    def __init__(self, initial, outputs):
        self.memory = bytearray(initial)
        self.outputs = outputs
        self.trace = []

    def read(self, address):
        return self.memory[address]

    def write(self, address, value):
        self.memory[address] = value & 255
        self.trace.append(("write", address, value & 255))

    def call(self, name, *args):
        port = self.memory[0x0864]
        self.trace.append(("call", name, *args))
        if name == "enumerate":
            self.memory[0x09a3] = self.outputs.get("enumerated_count", 0)
        if name == "cleanup" and self.outputs.get("cleanup_clears_count"):
            self.memory[0x09a3] = 0
        if name == "endpoint" and self.outputs.get("change_selected_port"):
            self.memory[0x0864] = self.outputs["change_selected_port"]
        value = self.outputs.get(name, 0)
        if isinstance(value, dict):
            value = value.get(port, value.get("default", 0))
        return value


class RecoveryOracle(ConfigurationOracle):
    def __init__(self, body, state):
        super().__init__(body, state, entry=0x8fff)

    def external_call(self, target):
        hooks = {
            0xa8e2: "reset_engine", 0xc492: "prepare", 0xc708: "discovery_status",
            0xc567: "finish_discovery", 0xc76f: "cleanup", 0xe19d: "probe_phase",
            0xe5d7: "ready_flag", 0x39a2: "apply_transition", 0xaaa5: "check_phase",
            0xe6a3: "complete_group", 0x377a: "publish_group"
        }
        return_targets = {0xc708, 0xe19d, 0xe5d7, 0xaaa5}
        if target in hooks:
            result = self.state.call(hooks[target])
            if target in return_targets:
                self.direct[7] = result
            return True
        if target in (0xe725, 0xe4fb):
            self.state.call("gpio", int(target == 0xe725))
            return True
        if target == 0xe736:
            reload = (self.direct[4] << 8) | self.direct[5]
            self.state.call("delay", self.direct[7], reload)
            return True
        if target == 0xcd24:
            self.state.call("discovery_mode", self.direct[7])
            return True
        if target == 0xa165:
            self.direct[7] = self.state.call("enumerate", self.direct[7], self.direct[5])
            return True
        if target == 0xd988:
            self.state.call("begin_transition", self.direct[7])
            return True
        if target == 0x03a4:
            self.direct[7] = self.state.call("endpoint", self.direct[7])
            return True
        return False


READ = ctypes.CFUNCTYPE(ctypes.c_uint8, ctypes.c_void_p, ctypes.c_uint16)
WRITE = ctypes.CFUNCTYPE(None, ctypes.c_void_p, ctypes.c_uint16, ctypes.c_uint8)
GPIO = ctypes.CFUNCTYPE(None, ctypes.c_void_p, ctypes.c_bool)
DELAY = ctypes.CFUNCTYPE(None, ctypes.c_void_p, ctypes.c_uint8, ctypes.c_uint16)
VOID = ctypes.CFUNCTYPE(None, ctypes.c_void_p)
ARG_VOID = ctypes.CFUNCTYPE(None, ctypes.c_void_p, ctypes.c_uint8)
RESULT = ctypes.CFUNCTYPE(ctypes.c_uint8, ctypes.c_void_p)
ARG_RESULT = ctypes.CFUNCTYPE(ctypes.c_uint8, ctypes.c_void_p, ctypes.c_uint8)
ENUMERATE = ctypes.CFUNCTYPE(ctypes.c_uint8, ctypes.c_void_p, ctypes.c_uint8, ctypes.c_uint8)


class Bus(ctypes.Structure):
    _fields_ = [
        ("context", ctypes.c_void_p), ("read8", READ), ("write8", WRITE),
        ("set_gpio_enabled", GPIO), ("delay_timer", DELAY),
        ("reset_connection_engine", VOID), ("set_discovery_mode", ARG_VOID),
        ("prepare_discovery", VOID), ("enumerate_connections", ENUMERATE),
        ("probe_discovery_status", RESULT), ("finish_discovery", VOID),
        ("cleanup_connections", VOID), ("poll_probe_phase", RESULT),
        ("poll_ready_flag", RESULT), ("begin_port_transition", ARG_VOID),
        ("apply_port_transition", VOID), ("poll_check_phase", RESULT),
        ("initialize_endpoint", ARG_RESULT), ("complete_connection_group", VOID),
        ("publish_connection_group", VOID)
    ]


def c_bus(state):
    return Bus(
        None, READ(lambda _, address: state.read(address)),
        WRITE(lambda _, address, value: state.write(address, value)),
        GPIO(lambda _, enabled: state.call("gpio", int(enabled))),
        DELAY(lambda _, selector, reload: state.call("delay", selector, reload)),
        VOID(lambda _: state.call("reset_engine")),
        ARG_VOID(lambda _, mode: state.call("discovery_mode", mode)),
        VOID(lambda _: state.call("prepare")),
        ENUMERATE(lambda _, mode, first: state.call("enumerate", mode, first)),
        RESULT(lambda _: state.call("discovery_status")),
        VOID(lambda _: state.call("finish_discovery")),
        VOID(lambda _: state.call("cleanup")),
        RESULT(lambda _: state.call("probe_phase")),
        RESULT(lambda _: state.call("ready_flag")),
        ARG_VOID(lambda _, enabled: state.call("begin_transition", enabled)),
        VOID(lambda _: state.call("apply_transition")),
        RESULT(lambda _: state.call("check_phase")),
        ARG_RESULT(lambda _, index: state.call("endpoint", index)),
        VOID(lambda _: state.call("complete_group")),
        VOID(lambda _: state.call("publish_group")))


def initial_memory():
    memory = bytearray(65536)
    memory[0xb432] = 7
    memory[0xe765] = 2
    memory[0x09a6] = 1
    memory[0x0002] = 0x33
    return memory


def work_address(index):
    return 0x06e9 + ((index * 9) & 255)


def scenarios():
    for tick in range(256):
        for active in (0, 1):
            for requested in (0, 1):
                for available in (0, 1):
                    memory = initial_memory()
                    memory[0x0b8a], memory[0x0b8b], memory[0x0b8c] = tick, active, requested
                    memory[0xb432] = 7 if available else 0
                    yield f"ticks-{tick}-{active}-{requested}-{available}", memory, {"enumerate": 1}

    phases = (1, 2, 3, 4, 5, 0x12, 0x13, 0x10, 0xfe)
    for phase in phases:
        for result in (0, 1, 2, 0xff):
            for port in (0, 1, 7):
                for work in (0, 1, 0x0f):
                    for event in (0, 0x12, 0x33):
                        memory = initial_memory()
                        memory[0x0b8a] = 24
                        memory[0x09a3] = 1
                        memory[0x0866] = port
                        memory[0x0872 + port * 0x22] = phase
                        memory[work_address(0)] = work
                        memory[0x0002] = event
                        outputs = {"ready_flag": result, "check_phase": result,
                                   "probe_phase": result, "endpoint": result}
                        yield f"phase-{phase}-{result}-{port}-{work}-{event}", memory, outputs

    for enumerate_result in (0, 1, 255):
        for count in (0, 1, 3):
            for retries in range(5):
                for discovery_status in (0, 1):
                    memory = initial_memory()
                    memory[0x0b8a] = 24
                    memory[0x0b8d] = retries
                    memory[0x0b36] = 8
                    for index in range(count):
                        memory[0x0866 + index] = index
                        memory[0x0872 + index * 0x22] = 3
                    outputs = {"enumerate": enumerate_result, "enumerated_count": count,
                               "discovery_status": discovery_status, "ready_flag": 1, "endpoint": 1}
                    yield f"discovery-{enumerate_result}-{count}-{retries}-{discovery_status}", memory, outputs

    for seed in range(250):
        randomizer = random.Random(seed)
        memory = initial_memory()
        memory[0x09a3] = randomizer.randrange(1, 5)
        memory[0x0b8a] = randomizer.randrange(256)
        memory[0x0002] = randomizer.choice((0, 0x12, 0x33))
        for index in range(memory[0x09a3]):
            memory[0x0866 + index] = index
            memory[0x0872 + index * 0x22] = randomizer.choice(phases)
            memory[work_address(index)] = randomizer.choice((0, 1, 0x0f))
        outputs = {"ready_flag": {i: randomizer.choice((0, 1, 255)) for i in range(4)},
                   "probe_phase": randomizer.choice((0, 1, 3, 0x12, 255)),
                   "check_phase": randomizer.choice((0, 1, 255)),
                   "endpoint": randomizer.choice((0, 1)), "cleanup_clears_count": bool(seed & 1)}
        yield f"mixed-{seed}", memory, outputs

    memory = initial_memory()
    memory[0x09a3] = 40
    memory[0x0b8a] = 24
    for index in range(40):
        memory[0x0866 + index] = index % 3
        memory[0x0872 + (index % 3) * 0x22] = 4
        memory[work_address(index)] = 1
    yield "work-table-multiply-wrap", memory, {}


def main():
    evidence = json.loads((ROOT / "src/connection_evidence.json").read_text())
    raw = (REPO / evidence["source"]).read_bytes()
    assert hashlib.sha256(raw).hexdigest() == evidence["sha256"]
    body = raw[4:-6]
    windows = 0
    for routine in evidence["routines"]:
        for part in routine["windows"]:
            data = body[part["body_start"]:part["body_end_exclusive"]]
            assert data == bytes.fromhex(part["raw_hex"])
            assert hashlib.sha256(data).hexdigest() == part["sha256"]
            assert part["file_start"] == part["body_start"] + 4
            windows += 1

    compiler = shutil.which("clang") or shutil.which("cc")
    if not compiler:
        raise SystemExit("A C11 compiler is required.")
    cases = 0
    executed = set()
    with tempfile.TemporaryDirectory(prefix="pdx-connection-verify-") as tmp:
        library = Path(tmp) / ("connection.dylib" if sys.platform == "darwin" else "connection.so")
        subprocess.run([compiler, "-std=c11", "-Wall", "-Wextra", "-Werror", "-fPIC",
                        "-dynamiclib" if sys.platform == "darwin" else "-shared",
                        str(ROOT / "src/connection.c"), "-o", str(library)], check=True)
        functions = ctypes.CDLL(str(library))
        functions.connection_poll_recovery.argtypes = [ctypes.POINTER(Bus)]
        functions.connection_poll_recovery.restype = ctypes.c_uint8
        for name, memory, outputs in scenarios():
            original = RecoveryState(memory, outputs)
            oracle = RecoveryOracle(body, original)
            expected_result = oracle.run()
            executed.update(oracle.executed)
            recovered = RecoveryState(memory, outputs)
            bus = c_bus(recovered)
            actual_result = functions.connection_poll_recovery(ctypes.byref(bus))
            assert expected_result == actual_result, (name, "R7 result", expected_result, actual_result)
            if recovered.memory != original.memory:
                mismatches = [(hex(i), a, b) for i, (a, b) in enumerate(zip(original.memory, recovered.memory)) if a != b]
                raise AssertionError((name, "XDATA mismatch", mismatches[:20]))
            if recovered.trace != original.trace:
                first = next((i for i, pair in enumerate(zip(original.trace, recovered.trace)) if pair[0] != pair[1]), None)
                raise AssertionError((name, "write/call trace mismatch", first,
                                      original.trace[first:first + 8] if first is not None else len(original.trace),
                                      recovered.trace[first:first + 8] if first is not None else len(recovered.trace)))
            cases += 1

    listing = ROOT / "images/as_usb4_240129_00_00_00_pdx/bank0/instructions.asm"
    core_sites = set()
    for line in listing.read_text().splitlines():
        if line and not line.startswith(";"):
            address = int(line.split()[0], 16)
            if 0x8fff <= address < 0x927b:
                core_sites.add(address)
    missing = core_sites - executed
    assert not missing, ("untested core instruction sites", [hex(a) for a in sorted(missing)])

    print(json.dumps({"passed": True, "source_windows": windows, "recovery_cases": cases,
                      "original_instruction_sites_executed": len(executed),
                      "core_instruction_sites": len(core_sites),
                      "core_instruction_sites_executed": len(core_sites & executed),
                      "comparison": "Full XDATA, ordered writes/calls, and original R7 result versus original 8051 execution",
                      "scope": "Complete 8FFF..927A state machine; listed external operations modeled by identical hooks"}, indent=2))


if __name__ == "__main__":
    main()
