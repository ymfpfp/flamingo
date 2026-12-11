#!/usr/bin/env python3
"""Compare the complete configuration C module with the original 8051 bytes.

The oracle executes the original loader, candidate reader, and compiler helpers.
SPI transfers and the two unresolved feature calls use the same explicit hooks
as the C interface. The comparison includes all XDATA bytes and write/call order.
Register and IDATA compiler scratch state are not part of this C interface.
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

ROOT = Path(__file__).resolve().parents[1]
REPO = ROOT.parents[1]
CONFIG_BUFFER = 0x7000


class State:
    def __init__(self, initial, candidates, suppress_second=False):
        self.memory = bytearray(initial)
        self.candidates = candidates
        self.suppress_second = suppress_second
        self.trace = []
        self.spi_reads = 0

    def read(self, address):
        return self.memory[address]

    def write(self, address, value):
        self.memory[address] = value & 255
        self.trace.append(("write", address, value & 255))

    def spi(self, opcode, mode):
        address = int.from_bytes(self.memory[0x0add:0x0ae1], "big")
        count = int.from_bytes(self.memory[0x0ae1:0x0ae3], "big")
        self.trace.append(("spi", opcode, mode, address, count))
        assert opcode == 3 and mode == 3 and count == 128
        table = self.candidates[min(self.spi_reads, len(self.candidates) - 1)]
        self.memory[CONFIG_BUFFER:CONFIG_BUFFER + 128] = table
        self.spi_reads += 1

    def feature_zero(self):
        self.trace.append(("feature", 0))
        if self.suppress_second:
            self.memory[0x0b36] &= ~4

    def feature_two(self):
        self.trace.append(("feature", 2))


class ConfigurationOracle:
    """Small instruction interpreter for the exact evidenced code paths."""
    def __init__(self, body, state, entry=0x928d, argument=0):
        self.code = body
        self.state = state
        self.pc = entry
        self.acc = 0
        self.carry = 0
        self.dptr = 0
        self.direct = bytearray(256)
        self.direct[7] = argument
        self.stack = []
        self.executed = set()

    def external_call(self, target):
        if target == 0xbd0b:
            self.state.spi(self.direct[7], self.direct[5])
        elif target == 0xdb30:
            self.state.feature_zero()
        elif target == 0x0485:
            self.state.feature_two()
        else:
            return False
        return True

    def set_direct(self, address, value):
        value &= 255
        if address == 0xe0:
            self.acc = value
        elif address == 0x82:
            self.dptr = (self.dptr & 0xff00) | value
        elif address == 0x83:
            self.dptr = (self.dptr & 255) | (value << 8)
        else:
            self.direct[address] = value

    def get_direct(self, address):
        if address == 0xe0:
            return self.acc
        if address == 0x82:
            return self.dptr & 255
        if address == 0x83:
            return self.dptr >> 8
        return self.direct[address]

    def branch(self, offset):
        self.pc = (self.pc + (offset if offset < 128 else offset - 256)) & 0xffff

    def run(self):
        for _ in range(40000):
            site = self.pc
            self.executed.add(site)
            op = self.code[self.pc]
            self.pc += 1
            if op == 0xe4:  # CLR A does not clear carry.
                self.acc = 0
            elif op == 0x90:
                self.dptr = int.from_bytes(self.code[self.pc:self.pc + 2], "big")
                self.pc += 2
            elif op == 0xf0:
                self.state.write(self.dptr, self.acc)
            elif op == 0xe0:
                self.acc = self.state.read(self.dptr)
            elif op == 0x04:
                self.acc = (self.acc + 1) & 255
            elif op == 0xa3:
                self.dptr = (self.dptr + 1) & 0xffff
            elif op == 0x74:
                self.acc = self.code[self.pc]
                self.pc += 1
            elif 0xf8 <= op <= 0xff:
                self.direct[op - 0xf8] = self.acc
            elif 0xe8 <= op <= 0xef:
                self.acc = self.direct[op - 0xe8]
            elif op in (0xc3, 0xd3):
                self.carry = int(op == 0xd3)
            elif op == 0x94:
                result = self.acc - self.code[self.pc] - self.carry
                self.pc += 1
                self.acc, self.carry = result & 255, int(result < 0)
            elif op in (0x40, 0x50, 0x60, 0x70, 0x80):
                offset = self.code[self.pc]
                self.pc += 1
                take = {0x40: bool(self.carry), 0x50: not self.carry,
                        0x60: self.acc == 0, 0x70: self.acc != 0, 0x80: True}[op]
                if take:
                    self.branch(offset)
            elif op in (0x02, 0x12):
                target = int.from_bytes(self.code[self.pc:self.pc + 2], "big")
                self.pc += 2
                if op == 0x12 and self.external_call(target):
                    pass
                else:
                    if op == 0x12:
                        self.stack.append(self.pc)
                    self.pc = target
            elif op == 0x64:
                self.acc ^= self.code[self.pc]
                self.pc += 1
            elif 0x68 <= op <= 0x6f:
                self.acc ^= self.direct[op - 0x68]
            elif 0x78 <= op <= 0x7f:
                self.direct[op - 0x78] = self.code[self.pc]
                self.pc += 1
            elif op in (0x24, 0x34):
                result = self.acc + self.code[self.pc] + (self.carry if op == 0x34 else 0)
                self.pc += 1
                self.acc, self.carry = result & 255, int(result > 255)
            elif 0x28 <= op <= 0x2f:
                result = self.acc + self.direct[op - 0x28]
                self.acc, self.carry = result & 255, int(result > 255)
            elif op in (0x25, 0x35):
                result = self.acc + self.get_direct(self.code[self.pc]) + (self.carry if op == 0x35 else 0)
                self.pc += 1
                self.acc, self.carry = result & 255, int(result > 255)
            elif op == 0xf5:
                self.set_direct(self.code[self.pc], self.acc)
                self.pc += 1
            elif op == 0xe5:
                self.acc = self.get_direct(self.code[self.pc])
                self.pc += 1
            elif 0x88 <= op <= 0x8f:
                self.set_direct(self.code[self.pc], self.direct[op - 0x88])
                self.pc += 1
            elif 0xa8 <= op <= 0xaf:
                self.direct[op - 0xa8] = self.get_direct(self.code[self.pc])
                self.pc += 1
            elif op == 0x75:
                self.set_direct(self.code[self.pc], self.code[self.pc + 1])
                self.pc += 2
            elif 0x08 <= op <= 0x0f:
                self.direct[op - 0x08] = (self.direct[op - 0x08] + 1) & 255
            elif op == 0xb4:
                compare, offset = self.code[self.pc:self.pc + 2]
                self.pc += 2
                self.carry = int(self.acc < compare)
                if self.acc != compare:
                    self.branch(offset)
            elif op == 0xb5:
                compare = self.get_direct(self.code[self.pc])
                offset = self.code[self.pc + 1]
                self.pc += 2
                self.carry = int(self.acc < compare)
                if self.acc != compare:
                    self.branch(offset)
            elif 0xb8 <= op <= 0xbf:
                compare, offset = self.code[self.pc:self.pc + 2]
                self.pc += 2
                register = self.direct[op - 0xb8]
                self.carry = int(register < compare)
                if register != compare:
                    self.branch(offset)
            elif 0x98 <= op <= 0x9f:
                result = self.acc - self.direct[op - 0x98] - self.carry
                self.acc, self.carry = result & 255, int(result < 0)
            elif op == 0x14:
                self.acc = (self.acc - 1) & 255
            elif op == 0x05:
                address = self.code[self.pc]
                self.pc += 1
                self.set_direct(address, self.get_direct(address) + 1)
            elif op == 0x65:
                self.acc ^= self.get_direct(self.code[self.pc])
                self.pc += 1
            elif op == 0xa4:
                product = self.acc * self.get_direct(0xf0)
                self.acc = product & 255
                self.set_direct(0xf0, product >> 8)
                self.carry = 0
            elif op == 0xf4:
                self.acc ^= 255
            elif op == 0xc4:
                self.acc = ((self.acc << 4) | (self.acc >> 4)) & 255
            elif op == 0x13:
                self.acc, self.carry = ((self.carry << 7) | (self.acc >> 1)), self.acc & 1
            elif op == 0x33:
                self.acc, self.carry = ((self.acc << 1) | self.carry) & 255, self.acc >> 7
            elif op in (0x54, 0x44):
                immediate = self.code[self.pc]
                self.pc += 1
                self.acc = self.acc & immediate if op == 0x54 else self.acc | immediate
            elif op == 0x30:
                bit, offset = self.code[self.pc:self.pc + 2]
                self.pc += 2
                assert 0xe0 <= bit <= 0xe7, hex(bit)
                if not (self.acc & (1 << (bit - 0xe0))):
                    self.branch(offset)
            elif op == 0x22:
                if not self.stack:
                    return self.direct[7]
                self.pc = self.stack.pop()
            else:
                raise AssertionError(f"unsupported opcode {op:02x} at {site:04x}")
        raise AssertionError("original configuration code exceeded the step bound")


READ = ctypes.CFUNCTYPE(ctypes.c_uint8, ctypes.c_void_p, ctypes.c_uint16)
WRITE = ctypes.CFUNCTYPE(None, ctypes.c_void_p, ctypes.c_uint16, ctypes.c_uint8)
SPI = ctypes.CFUNCTYPE(None, ctypes.c_void_p, ctypes.c_uint8, ctypes.c_uint8)
FEATURE = ctypes.CFUNCTYPE(None, ctypes.c_void_p)


class Bus(ctypes.Structure):
    _fields_ = [("context", ctypes.c_void_p), ("read8", READ), ("write8", WRITE),
                ("execute_spi_command", SPI), ("configure_feature_zero", FEATURE),
                ("configure_feature_two", FEATURE)]


def c_bus(state):
    callbacks = (READ(lambda _, address: state.read(address)),
                 WRITE(lambda _, address, value: state.write(address, value)),
                 SPI(lambda _, opcode, mode: state.spi(opcode, mode)),
                 FEATURE(lambda _: state.feature_zero()), FEATURE(lambda _: state.feature_two()))
    return Bus(None, *callbacks)


def valid_table(seed, options, packed_a, packed_b):
    randomizer = random.Random(seed)
    data = bytearray(randomizer.randrange(256) for _ in range(128))
    # Exercise erased-byte replacement and optional-range skipping.
    data[4 + seed % 20] = 255
    data[0x18 + seed % 36] = 255
    data[0x44 + seed % 32] = 255
    data[0x3c] = 255 if seed & 1 else 0x20
    data[0x64] = 255 if seed & 2 else 0x20
    data[0x3d] = data[0x65] = 255
    for pair in range(3):
        if seed & (4 << pair):
            data[0x74 + pair * 2:0x76 + pair * 2] = b"\xff\xff"
    data[0x7a], data[0x7b], data[0x7d], data[0x7e] = packed_a, packed_b, options, 0x5a
    data[0x7f] = sum(data[4:127]) & 255
    return bytes(data)


def main():
    evidence = json.loads((ROOT / "src/configuration_evidence.json").read_text())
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

    initial = bytes(((address * 0x35) ^ (address >> 8) ^ 0xa7) & 255 for address in range(65536))
    invalid = bytes([255]) * 128
    cases = []
    for option in range(256):
        table = valid_table(option, option, option, option ^ 255)
        prefix = option % 6
        candidates = [invalid] * prefix + [table] + [invalid] * (5 - prefix)
        cases.append((f"options-{option:02x}-attempt-{prefix}", candidates, bool(option & 4)))
    for index in range(150):
        randomizer = random.Random(index + 1000)
        table = valid_table(index + 1000, randomizer.randrange(256), randomizer.randrange(256), randomizer.randrange(256))
        prefix = randomizer.randrange(6)
        corrupt = bytearray(table); corrupt[127] ^= 1
        candidates = [bytes(corrupt)] * prefix + [table] + [invalid] * (5 - prefix)
        cases.append((f"mixed-{index}", candidates, bool(index & 1)))
    cases.append(("all-erased", [invalid] * 6, False))
    corrupt = bytearray(valid_table(0, 0, 0, 0)); corrupt[127] ^= 1
    cases.append(("six-checksum-failures", [bytes(corrupt)] * 6, False))

    with tempfile.TemporaryDirectory(prefix="pdx-config-verify-") as tmp:
        library = Path(tmp) / ("configuration.dylib" if sys.platform == "darwin" else "configuration.so")
        subprocess.run([compiler, "-std=c11", "-Wall", "-Wextra", "-Werror", "-fPIC",
                        "-dynamiclib" if sys.platform == "darwin" else "-shared",
                        str(ROOT / "src/configuration.c"), "-o", str(library)], check=True)
        functions = ctypes.CDLL(str(library))
        functions.configuration_load.argtypes = [ctypes.POINTER(Bus)]
        functions.configuration_load.restype = None
        functions.configuration_read_candidate.argtypes = [ctypes.POINTER(Bus), ctypes.c_uint8]
        functions.configuration_read_candidate.restype = ctypes.c_bool

        for name, candidates, suppress_second in cases:
            original = State(initial, candidates, suppress_second)
            ConfigurationOracle(body, original).run()
            recovered = State(initial, candidates, suppress_second)
            bus = c_bus(recovered)
            functions.configuration_load(ctypes.byref(bus))
            if recovered.memory != original.memory:
                mismatches = [(hex(i), a, b) for i, (a, b) in enumerate(zip(original.memory, recovered.memory)) if a != b]
                raise AssertionError((name, "XDATA mismatch", mismatches[:20]))
            if recovered.trace != original.trace:
                first = next((i for i, pair in enumerate(zip(original.trace, recovered.trace)) if pair[0] != pair[1]), None)
                raise AssertionError((name, "write/call trace mismatch", first,
                                      original.trace[first:first + 5] if first is not None else len(original.trace),
                                      recovered.trace[first:first + 5] if first is not None else len(recovered.trace)))

        reader_cases = 0
        for table_selector in (0, 1, 2, 255):
            for attempt in (*range(8), 255):
                memory = bytearray(initial); memory[0x0213] = table_selector
                original = State(memory, [invalid])
                result = ConfigurationOracle(body, original, 0xda7e, attempt).run()
                recovered = State(memory, [invalid])
                bus = c_bus(recovered)
                actual = functions.configuration_read_candidate(ctypes.byref(bus), attempt)
                assert actual == bool(result), (table_selector, attempt, "result")
                assert recovered.memory == original.memory, (table_selector, attempt, "XDATA")
                assert recovered.trace == original.trace, (table_selector, attempt, "trace")
                reader_cases += 1

    print(json.dumps({"passed": True, "source_windows": windows, "loader_cases": len(cases),
                      "candidate_reader_cases": reader_cases, "option_values": 256,
                      "comparison": "All XDATA bytes plus ordered writes and SPI/feature calls against original 8051 bytes",
                      "opaque_calls": ["SPI engine BD0B", "feature setup DB30", "feature setup bank1 ECD9"]}, indent=2))


if __name__ == "__main__":
    main()
