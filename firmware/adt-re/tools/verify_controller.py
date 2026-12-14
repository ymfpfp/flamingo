#!/usr/bin/env python3
"""Compare the recovered CE2F and DCED leaves with original 8051 bytes.

The oracle executes both leaves and every reached helper, without service stubs.
Comparison covers ordered XDATA accesses and full XDATA in static and changing
read-value scenarios. Physical register roles, timing and the C ABI are outside
this comparison. No hardware access is performed.
"""
from __future__ import annotations

import ctypes
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
REPO = ROOT.parents[1]
ADDRESSES = (0xcc30, 0xe710, 0xc6a8, 0xcc33, 0xe324, 0xcc3b, 0xe717,
             0xcc3e, 0xe716, 0xcc39, 0xcc3a, 0xcc38, 0xca06, 0xca81)

HARNESS = r'''
#include "controller.h"
#include "platform.h"
#include <assert.h>
#include <string.h>

_Alignas(16) volatile uint8_t firmware_xdata[65536];
uint32_t trace_count, trace_events[64][3];
static uint8_t read_counts[65536];
static bool changing_reads;

static void record(unsigned kind, uint16_t address, uint8_t value)
{
    assert(trace_count < 64);
    trace_events[trace_count][0] = kind;
    trace_events[trace_count][1] = address;
    trace_events[trace_count][2] = value;
    ++trace_count;
}

uint8_t register_read(uint16_t address)
{
    if (changing_reads) {
        ++read_counts[address];
        firmware_xdata[address] = (uint8_t)(firmware_xdata[address] +
                                          17u * read_counts[address]);
    }
    uint8_t value = firmware_xdata[address];
    record(1, address, value);
    return value;
}

void register_write(uint16_t address, uint8_t value)
{
    firmware_xdata[address] = value;
    record(2, address, value);
}

void begin_case(bool change_on_read)
{
    trace_count = 0;
    changing_reads = change_on_read;
    memset(read_counts, 0, sizeof read_counts);
}
'''


class ControllerOracle:
    def __init__(self, body, initial, changing_reads):
        self.body = body
        self.memory = bytearray(initial)
        self.changing_reads = changing_reads
        self.read_counts = {}
        self.trace, self.stack, self.visited = [], [], set()
        self.accumulator = self.dptr = 0

    def read(self, address):
        if self.changing_reads:
            count = self.read_counts.get(address, 0) + 1
            self.read_counts[address] = count
            self.memory[address] = (self.memory[address] + 17 * count) & 0xff
        value = self.memory[address]
        self.trace.append((1, address, value))
        return value

    def run(self, entry=0xce2f, mode=0):
        pc = entry
        for _ in range(256):
            self.visited.add(pc)
            site, opcode = pc, self.body[pc]
            pc += 1
            if opcode == 0x90:
                self.dptr = int.from_bytes(self.body[pc:pc + 2], "big")
                pc += 2
            elif opcode == 0xe0:
                self.accumulator = self.read(self.dptr)
            elif opcode == 0xf0:
                self.memory[self.dptr] = self.accumulator
                self.trace.append((2, self.dptr, self.accumulator))
            elif opcode in (0x54, 0x44):
                operand = self.body[pc]
                pc += 1
                self.accumulator = (self.accumulator & operand if opcode == 0x54
                                    else self.accumulator | operand)
            elif opcode == 0x74:
                self.accumulator = self.body[pc]
                pc += 1
            elif opcode == 0xe4:
                self.accumulator = 0
            elif opcode == 0xef:
                self.accumulator = mode
            elif opcode == 0xa3:
                self.dptr = (self.dptr + 1) & 0xffff
            elif opcode == 0x12:
                target = int.from_bytes(self.body[pc:pc + 2], "big")
                pc += 2
                self.stack.append(pc)
                pc = target
            elif opcode == 0x22:
                if not self.stack:
                    return
                pc = self.stack.pop()
            elif opcode == 0x30:
                bit, offset = self.body[pc:pc + 2]
                pc += 2
                assert 0xe0 <= bit <= 0xe7
                if not self.accumulator & (1 << (bit & 7)):
                    pc += offset if offset < 128 else offset - 256
            elif opcode in (0x60, 0x80):
                offset = self.body[pc]
                pc += 1
                if opcode == 0x80 or self.accumulator == 0:
                    pc += offset if offset < 128 else offset - 256
            elif opcode == 0xb4:
                value, offset = self.body[pc:pc + 2]
                pc += 2
                if self.accumulator != value:
                    pc += offset if offset < 128 else offset - 256
            else:
                raise AssertionError(f"Unmodeled opcode {opcode:02X} at {site:04X}")
        raise AssertionError("Controller setup exceeded its instruction bound")


def main():
    evidence = json.loads((ROOT / "src/controller_evidence.json").read_text())
    image = (REPO / evidence["source"]).read_bytes()
    assert hashlib.sha256(image).hexdigest() == evidence["sha256"]
    body = image[4:-6]
    for window in evidence["windows"]:
        raw = body[window["body_start"]:window["body_end_exclusive"]]
        assert raw == bytes.fromhex(window["raw_hex"])
        assert hashlib.sha256(raw).hexdigest() == window["sha256"]
    compiler = shutil.which("clang") or shutil.which("cc")
    if compiler is None:
        raise SystemExit("A C11 compiler is required")
    visited, cases, mode_cases = set(), 0, 0
    with tempfile.TemporaryDirectory(prefix="pdx-controller-") as directory:
        temp = Path(directory)
        harness, library_path = temp / "harness.c", temp / "controller.so"
        harness.write_text(HARNESS)
        subprocess.run([compiler, "-std=c11", "-Wall", "-Wextra", "-Werror", "-shared", "-fPIC",
                        "-I", str(ROOT / "src"), str(harness), str(ROOT / "src/controller.c"),
                        "-o", str(library_path)], check=True)
        library = ctypes.CDLL(str(library_path))
        memory = (ctypes.c_uint8 * 65536).in_dll(library, "firmware_xdata")
        traces = ((ctypes.c_uint32 * 3) * 64).in_dll(library, "trace_events")
        count = ctypes.c_uint32.in_dll(library, "trace_count")
        library.begin_case.argtypes = [ctypes.c_bool]
        library.controller_apply_early_register_setup.argtypes = []
        library.controller_apply_early_register_setup.restype = None
        library.controller_apply_mode_register.argtypes = [ctypes.c_uint8]
        library.controller_apply_mode_register.restype = None
        for seed in range(256):
            initial = bytearray([seed]) * 65536
            for index, address in enumerate(ADDRESSES):
                initial[address] = (seed * (2 * index + 1) + index * 19) & 0xff
            for changing_reads in (False, True):
                ctypes.memmove(memory, bytes(initial), len(initial))
                library.begin_case(changing_reads)
                library.controller_apply_early_register_setup()
                actual = [tuple(traces[index]) for index in range(count.value)]
                oracle = ControllerOracle(body, initial, changing_reads)
                oracle.run()
                visited.update(oracle.visited)
                assert actual == oracle.trace, (seed, changing_reads, actual, oracle.trace)
                assert bytes(memory) == oracle.memory, (seed, changing_reads, "XDATA differs")
                assert sum(event[0] == 2 for event in actual) == 17
                cases += 1
        # Exercise every mode with the tested flag clear/set. Repeat with the
        # unrelated flag bits all clear/all set; preserve the prior E7E3 value
        # on every unhandled argument when the flag is set.
        for mode in range(256):
            for flags in (0x00, 0x20, 0xdf, 0xff):
                initial = bytearray([mode]) * 65536
                initial[0x0b36] = flags
                initial[0xe7e3] = (73 * mode + 19) & 0xff
                ctypes.memmove(memory, bytes(initial), len(initial))
                library.begin_case(False)
                library.controller_apply_mode_register(mode)
                actual = [tuple(traces[index]) for index in range(count.value)]
                oracle = ControllerOracle(body, initial, False)
                oracle.run(entry=0xdced, mode=mode)
                visited.update(oracle.visited)
                assert actual == oracle.trace, (mode, flags, actual, oracle.trace)
                assert bytes(memory) == oracle.memory, (mode, flags, "Mode XDATA differs")
                assert actual[0] == (1, 0x0b36, flags)
                should_write = not flags & 0x20 or mode in (0, 1, 2, 4, 0xff)
                assert len(actual) == (2 if should_write else 1)
                mode_cases += 1
    expected = set()
    listing = ROOT / "images/as_usb4_240129_00_00_00_pdx/bank0/instructions.asm"
    for line in listing.read_text().splitlines():
        if not line or line.startswith(";"):
            continue
        address = int(line.split()[0], 16)
        if any(window["body_start"] <= address < window["body_end_exclusive"]
               for window in evidence["windows"]):
            expected.add(address)
    assert visited == expected, ("Instruction coverage differs", expected - visited, visited - expected)
    print(json.dumps({
        "passed": True, "behavior_cases": cases + mode_cases,
        "early_setup_cases": cases, "mode_register_cases": mode_cases,
        "initial_values_per_register": 256, "read_modes": ["static", "changes on each read"],
        "early_setup_writes_per_case": 17, "original_instruction_sites": len(visited),
        "mode_argument_values": 256, "mode_flag_byte_values": [0x00, 0x20, 0xdf, 0xff],
        "compared": ["ordered XDATA reads and writes", "full XDATA", "all reached bit helpers", "all mode arguments"],
        "scope": evidence["scope"],
    }, indent=2))


if __name__ == "__main__":
    main()
