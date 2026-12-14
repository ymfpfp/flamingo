#!/usr/bin/env python3
"""Compare readable board initialization with the original bounded 8051 code.

The original board sequence, UART initialization, timer wait, timer start/stop,
and system-enable helper execute from vendor bytes. Configuration loading and
unresolved stage calls are matching non-mutating boundaries on both sides.
This does not prove the unrecovered stage callees or physical UART/timer behavior.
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
SOURCE = REPO / "outputs/pdx-firmware-research-2026-12-08/firmware/AS_USB4_240129_00_00_00  PDX.bin"
SNAPSHOTS = (0x09a4, 0xc801, 0xc6b3, 0xcc10, 0xcc11, 0xcc12, 0xcc13,
             0xcc32, 0xcc33, 0xcc34, 0xe7fa, 0xc004, 0xc007, 0xca2e)
CONFIGURATION_BOUNDARY = 65535

HARNESS = r'''
#include "board.h"
#include "platform.h"
#include "configuration.h"
#include <assert.h>
#include <stddef.h>

_Alignas(16) volatile uint8_t firmware_xdata[65536], firmware_idata[256];
volatile bool interrupts_enabled, external_interrupt0_enabled, external_interrupt1_enabled;
volatile bool external_interrupt0_high_priority, external_interrupt1_high_priority;
uint32_t trace_count, trace_events[512][4];
static unsigned timer_delay, ready_delay, timer_reads, ready_reads;
static uint8_t ready_mask;
static const uint16_t addresses[] = { SNAPSHOT_ADDRESSES };

static uint32_t snapshot(void)
{
    uint32_t value = 2166136261u;
    for (size_t index = 0; index < sizeof addresses / sizeof *addresses; ++index)
        value = (value ^ firmware_xdata[addresses[index]]) * 16777619u;
    return value;
}

static void record(unsigned kind, unsigned address, unsigned value, uint32_t state)
{
    assert(trace_count < 512);
    trace_events[trace_count][0] = kind;
    trace_events[trace_count][1] = address;
    trace_events[trace_count][2] = value;
    trace_events[trace_count][3] = state;
    ++trace_count;
}

uint8_t register_read(uint16_t address)
{
    if (address == 0xcc11) {
        firmware_xdata[address] = (firmware_xdata[address] & 0xfdu) |
            (timer_reads++ >= timer_delay ? 2u : 0u);
    }
    if (address == 0xc6b3) {
        firmware_xdata[address] = (firmware_xdata[address] & 0xcfu) |
            (ready_reads++ >= ready_delay ? ready_mask : 0u);
    }
    uint8_t value = firmware_xdata[address];
    record(1, address, value, 0);
    return value;
}

void register_write(uint16_t address, uint8_t value)
{
    firmware_xdata[address] = value;
    if (address == 0xcc11 && value == 1) timer_reads = 0;
    record(2, address, value, 0);
}

void firmware_service_run(enum firmware_service service)
{ record(3, service, 0, snapshot()); }
void firmware_service_run_u8(enum firmware_service service, uint8_t argument)
{ record(3, service, 0x10000u | argument, snapshot()); }
uint8_t firmware_service_result(enum firmware_service service)
{ record(3, service, 0x20000u, snapshot()); return 0; }
void firmware_log_code_string(uint16_t address)
{ record(4, address, 0, snapshot()); }

void configuration_load(struct configuration_bus *bus)
{
    assert(bus && bus->read8 && bus->write8 && bus->execute_spi_command);
    assert(bus->configure_feature_zero && bus->configure_feature_two);
    record(3, 65535u, 0, snapshot());
}

void begin_case(unsigned timer_wait, unsigned ready_wait, uint8_t mask)
{
    trace_count = 0;
    timer_delay = timer_wait; ready_delay = ready_wait; ready_mask = mask;
    timer_reads = ready_reads = 0;
}
'''


class BoardOracle:
    def __init__(self, body, initial, services, stubs, timer_delay, ready_delay, ready_mask):
        self.code = body
        self.memory = bytearray(initial)
        self.services, self.stubs = services, stubs
        self.timer_delay, self.ready_delay, self.ready_mask = timer_delay, ready_delay, ready_mask
        self.timer_reads = self.ready_reads = 0
        self.trace, self.stack = [], []
        self.registers = [0] * 8
        self.accumulator = self.dptr = 0
        self.visited = set()

    def snapshot(self):
        value = 2166136261
        for address in SNAPSHOTS:
            value = ((value ^ self.memory[address]) * 16777619) & 0xffffffff
        return value

    def read(self, address):
        if address == 0xcc11:
            self.memory[address] = (self.memory[address] & 0xfd) | (2 if self.timer_reads >= self.timer_delay else 0)
            self.timer_reads += 1
        if address == 0xc6b3:
            self.memory[address] = (self.memory[address] & 0xcf) | (self.ready_mask if self.ready_reads >= self.ready_delay else 0)
            self.ready_reads += 1
        value = self.memory[address]
        self.trace.append((1, address, value, 0))
        return value

    def write(self, address, value):
        self.memory[address] = value
        if address == 0xcc11 and value == 1:
            self.timer_reads = 0
        if address >= 0x8000:
            self.trace.append((2, address, value, 0))

    def invoke(self, target, tail=False):
        bank, target = self.stubs.get(target, (0, target))
        if (bank, target) in self.services:
            self.trace.append((3, self.services[(bank, target)], 0, self.snapshot()))
            if tail:
                return self.return_from_call()
            return False
        assert bank == 0 and target in {0x5256, 0xe4e1, 0xe736, 0xe457, 0xe824}, (bank, hex(target))
        if not tail:
            self.stack.append(self.pc)
        self.pc = target
        return False

    def return_from_call(self):
        if not self.stack:
            return True
        self.pc = self.stack.pop()
        return False

    def run(self, entry=0x4b7e):
        self.pc = entry
        for _ in range(2000):
            site = self.pc
            self.visited.add(site)
            opcode = self.code[self.pc]
            operand = self.code[self.pc+1:self.pc+3]
            self.pc += 1
            if opcode == 0x90:
                self.dptr = int.from_bytes(operand, "big")
                self.pc += 2
            elif opcode == 0xe0:
                self.accumulator = self.read(self.dptr)
            elif opcode == 0xf0:
                self.write(self.dptr, self.accumulator)
            elif opcode == 0xa3:
                self.dptr = (self.dptr + 1) & 0xffff
            elif opcode == 0x74:
                self.accumulator = operand[0]
                self.pc += 1
            elif opcode in (0x54, 0x44):
                if opcode == 0x54:
                    self.accumulator &= operand[0]
                else:
                    self.accumulator |= operand[0]
                self.pc += 1
            elif 0x78 <= opcode <= 0x7f:
                self.registers[opcode & 7] = operand[0]
                self.pc += 1
            elif 0xe8 <= opcode <= 0xef:
                self.accumulator = self.registers[opcode & 7]
            elif opcode == 0x4f:
                self.accumulator |= self.registers[7]
            elif opcode == 0xaf:
                assert operand[0] < 8
                self.registers[7] = self.registers[operand[0]]
                self.pc += 1
            elif opcode == 0x12:
                self.pc += 2
                if self.invoke(int.from_bytes(operand, "big")):
                    return
            elif opcode == 0x02:
                self.pc += 2
                if self.invoke(int.from_bytes(operand, "big"), tail=True):
                    return
            elif opcode == 0x22:
                if self.return_from_call():
                    return
            elif opcode == 0x60:
                self.pc += 1
                if self.accumulator == 0:
                    self.pc = (self.pc + (operand[0] if operand[0] < 128 else operand[0] - 256)) & 0xffff
            elif opcode == 0x30:
                assert operand[0] == 0xe1
                self.pc += 2
                if not (self.accumulator & 2):
                    self.pc = (self.pc + (operand[1] if operand[1] < 128 else operand[1] - 256)) & 0xffff
            else:
                raise AssertionError(f"unsupported instruction {opcode:02x} at {site:04x}")
        raise AssertionError("board initialization exceeded bounded readiness input")


def main():
    image = SOURCE.read_bytes()
    body = image[4:-6]
    evidence = json.loads((ROOT / "src/board_evidence.json").read_text())
    assert hashlib.sha256(image).hexdigest() == evidence["sha256"]
    for window in evidence["windows"]:
        data = body[window["body_start"]:window["body_end_exclusive"]]
        assert data == bytes.fromhex(window["raw_hex"])
        assert hashlib.sha256(data).hexdigest() == window["sha256"]
    records = json.loads((ROOT / "src/services.json").read_text())["services"]
    services = {(item["bank"], item["cpu_address"]): item["index"] for item in records
                if item["service"] in evidence["stage_services"]}
    assert len(services) == len(evidence["stage_services"])
    services[(0, 0x928d)] = CONFIGURATION_BOUNDARY
    layout = json.loads((ROOT / "images/as_usb4_240129_00_00_00_pdx/manifest.json").read_text())["layout"]
    stubs = {item["cpu_address"]: (item["target_bank"], item["target_cpu_address"]) for item in layout["stubs"]}
    for stub in layout["stubs"]:
        assert body[stub["body_offset"]:stub["body_offset"]+5] == bytes.fromhex(stub["bytes_hex"])
    compiler = shutil.which("clang") or shutil.which("cc")
    if not compiler:
        raise SystemExit("A C11 compiler is required")
    cases, uart_cases, visited = 0, 0, set()
    with tempfile.TemporaryDirectory(prefix="pdx-board-") as directory:
        temp = Path(directory)
        harness = temp / "harness.c"
        harness.write_text(HARNESS.replace("SNAPSHOT_ADDRESSES", ",".join(hex(address) for address in SNAPSHOTS)))
        library_path = temp / "board.so"
        subprocess.run([compiler, "-std=c11", "-Wall", "-Wextra", "-Werror", "-shared", "-fPIC",
                        "-I", str(ROOT / "src"), str(harness), str(ROOT / "src/board.c"),
                        str(ROOT / "src/flash.c"), str(ROOT / "src/uart.c"),
                        "-o", str(library_path)], check=True)
        library = ctypes.CDLL(str(library_path))
        memory = (ctypes.c_uint8 * 65536).in_dll(library, "firmware_xdata")
        traces = ((ctypes.c_uint32 * 4) * 512).in_dll(library, "trace_events")
        count = ctypes.c_uint32.in_dll(library, "trace_count")
        library.begin_case.argtypes = [ctypes.c_uint, ctypes.c_uint, ctypes.c_uint8]
        library.uart_initialize.argtypes = []
        library.uart_initialize.restype = None
        for seed in range(256):
            initial = bytes([seed]) * 65536
            for timer_delay in (0, 1, 3, 7):
                for ready_delay in (0, 1, 2, 5):
                    ready_mask = (0x10, 0x20, 0x30)[seed % 3]
                    ctypes.memmove(memory, initial, len(initial))
                    library.begin_case(timer_delay, ready_delay, ready_mask)
                    library.board_initialize()
                    actual_trace = [tuple(traces[index]) for index in range(count.value)]
                    oracle = BoardOracle(body, initial, services, stubs, timer_delay, ready_delay, ready_mask)
                    oracle.run()
                    visited.update(oracle.visited)
                    if actual_trace != oracle.trace:
                        first = next((index for index, pair in enumerate(zip(actual_trace, oracle.trace)) if pair[0] != pair[1]), min(len(actual_trace), len(oracle.trace)))
                        raise AssertionError(f"seed {seed}, timer {timer_delay}, readiness {ready_delay}, trace {first}: C {actual_trace[first:first+2]}, original {oracle.trace[first:first+2]}")
                    assert bytes(memory) == oracle.memory, (seed, timer_delay, ready_delay, "XDATA differs")
                    cases += 1
        # Exercise each UART register through every byte value independently of
        # the board's uniform-memory cases. Odd multipliers permute all 256
        # values while giving the three registers different initial contents.
        for seed in range(256):
            initial = bytearray([seed]) * 65536
            initial[0xc004] = seed
            initial[0xc007] = (73 * seed + 19) & 0xff
            initial[0xca2e] = (151 * seed + 79) & 0xff
            ctypes.memmove(memory, bytes(initial), len(initial))
            library.begin_case(0, 0, 0x10)
            library.uart_initialize()
            actual_trace = [tuple(traces[index]) for index in range(count.value)]
            oracle = BoardOracle(body, initial, services, stubs, 0, 0, 0x10)
            oracle.run(entry=0xe4e1)
            visited.update(oracle.visited)
            assert actual_trace == oracle.trace, (seed, "UART MMIO trace differs", actual_trace, oracle.trace)
            assert bytes(memory) == oracle.memory, (seed, "UART XDATA differs")
            uart_cases += 1
    expected_sites = set()
    for line in (ROOT / "images/as_usb4_240129_00_00_00_pdx/bank0/instructions.asm").read_text().splitlines():
        if line.startswith(";"):
            continue
        address = int(line.split()[0], 16)
        if any(window["body_start"] <= address < window["body_end_exclusive"] for window in evidence["windows"]):
            expected_sites.add(address)
    assert visited == expected_sites, ("unvisited or unexpected source instructions", expected_sites - visited, visited - expected_sites)
    print(json.dumps({"passed": True, "source_windows": len(evidence["windows"]),
                      "behavior_cases": cases, "original_instruction_sites": len(visited),
                      "initial_register_values": 256, "readiness_delay_pairs": 16,
                      "uart_initialization_cases": uart_cases,
                      "uart_initial_values_per_register": 256,
                      "compared": ["full XDATA", "ordered MMIO reads/writes", "stage/configuration call order", "state at each boundary"],
                      "scope": evidence["scope"]}, indent=2))


if __name__ == "__main__":
    main()
