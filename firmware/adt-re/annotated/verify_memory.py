#!/usr/bin/env python3
"""Compare four memory lifts against their original 8051 instruction windows.

The oracle interprets the recorded instruction bytes, including CJNE carry.
Callbacks model memory access. This tool never opens a hardware device.
"""

import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
REPO = HERE.parents[2]
STARTS = (0x0B04, 0x0B1F, 0x0C0B, 0x0C29)
KINDS = {"I": 1, "X": 2, "C": 3, "R": 4}


HARNESS = r'''
#include "pdx_memory.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

struct event {
    unsigned kind, is_write, page, observed_page, address, value;
};
static struct event observed;
static unsigned event_count;

static uint8_t byte_value(unsigned kind, uint8_t page, uint16_t address)
{
    return (uint8_t)((kind * 0x31u) ^ page ^ (address & 0xffu) ^ (address >> 8));
}

static void record(void *context, unsigned kind, unsigned is_write,
                   uint8_t page, uint16_t address, uint8_t value)
{
    struct pdx_memory_bus *bus = context;
    assert(event_count == 0);
    ++event_count;
    observed = (struct event){kind, is_write, page, bus->sfr93, address, value};
}

static uint8_t read_code(void *context, uint8_t page, uint16_t address)
{
    uint8_t value = byte_value(3, page, address);
    record(context, 3, 0, page, address, value);
    return value;
}
static uint8_t read_xdata(void *context, uint8_t page, uint16_t address)
{
    uint8_t value = byte_value(2, page, address);
    record(context, 2, 0, page, address, value);
    return value;
}
static void write_xdata(void *context, uint8_t page, uint16_t address, uint8_t value)
{
    record(context, 2, 1, page, address, value);
}
static uint8_t read_idata(void *context, uint8_t address)
{
    uint8_t value = byte_value(1, 0, address);
    record(context, 1, 0, 0, address, value);
    return value;
}
static void write_idata(void *context, uint8_t address, uint8_t value)
{
    record(context, 1, 1, 0, address, value);
}
static uint8_t read_indirect_xdata(void *context, uint8_t page, uint8_t address)
{
    uint8_t value = byte_value(4, page, address);
    record(context, 4, 0, page, address, value);
    return value;
}
static void write_indirect_xdata(void *context, uint8_t page,
                                 uint8_t address, uint8_t value)
{
    record(context, 4, 1, page, address, value);
}

int main(void)
{
    const uint16_t addresses[] = {0, 0x80fe, 0xffff};
    const uint8_t pages[] = {0, 0xa5};
    struct pdx_memory_bus bus = {
        .sfr93 = 0, .read_code_dptr = read_code,
        .read_xdata_dptr = read_xdata, .write_xdata_dptr = write_xdata,
        .read_idata_r1 = read_idata, .write_idata_r1 = write_idata,
        .read_xdata_r1 = read_indirect_xdata,
        .write_xdata_r1 = write_indirect_xdata
    };
    bus.context = &bus;
    for (unsigned mode = 0; mode < 4; ++mode) {
        for (unsigned p = 0; p < 2; ++p) {
            for (unsigned a = 0; a < 3; ++a) {
                for (unsigned tag = 0; tag < 256; ++tag) {
                    uint16_t address = addresses[a];
                    uint8_t accumulator = (uint8_t)(tag * 37u + mode * 19u + (address & 255u));
                    uint8_t result = accumulator;
                    bus.sfr93 = pages[p];
                    memset(&observed, 0, sizeof observed);
                    event_count = 0;
                    switch (mode) {
                    case 0: result = pdx_paged_read_0b04(&bus, tag, address); break;
                    case 1: pdx_paged_write_0b1f(&bus, tag, address, accumulator); break;
                    case 2: result = pdx_generic_read_0c0b(&bus, tag, address); break;
                    case 3: pdx_generic_write_0c29(&bus, tag, address, accumulator); break;
                    }
                    printf("%u %u %u %u %u %u %u %u %u %u %u %u %u %u\n",
                           mode, tag, pages[p], address, accumulator, result,
                           bus.sfr93, event_count, observed.kind, observed.is_write,
                           observed.page, observed.observed_page,
                           observed.address, observed.value);
                }
            }
        }
    }
    return 0;
}
'''


def byte_value(kind, page, address):
    return ((kind * 0x31) ^ page ^ (address & 255) ^ (address >> 8)) & 255


def interpret(body, start, tag, address, accumulator, initial_page):
    """Execute only the original, bounded memory-helper instruction set."""
    pc, page, carry = start, initial_page, False
    dptr = 0
    events = []

    def access(kind, write, operand):
        nonlocal accumulator
        effective_page = 0 if kind == 1 else page
        value = accumulator if write else byte_value(kind, effective_page, operand)
        events.append([kind, int(write), effective_page, page, operand, value])
        if not write:
            accumulator = value

    for _ in range(64):
        opcode = body[pc]
        pc += 1
        if opcode == 0x22:  # RET
            return accumulator, page, [len(events)] + (events[0] if events else [0] * 6)
        if opcode == 0x02:  # LJMP
            pc = int.from_bytes(body[pc:pc + 2], "big")
        elif opcode == 0xBB:  # CJNE R3,#imm,relative
            value, relative = body[pc:pc + 2]
            pc += 2
            carry = tag < value
            if tag != value:
                pc += relative if relative < 128 else relative - 256
        elif opcode in (0x40, 0x50):  # JC / JNC
            relative = body[pc]
            pc += 1
            if carry == (opcode == 0x40):
                pc += relative if relative < 128 else relative - 256
        elif opcode == 0x89 and body[pc] == 0x82:  # MOV DPL,R1
            dptr = (dptr & 0xFF00) | (address & 255)
            pc += 1
        elif opcode == 0x8A and body[pc] == 0x83:  # MOV DPH,R2
            dptr = (dptr & 255) | (address & 0xFF00)
            pc += 1
        elif opcode == 0x8B and body[pc] == 0x93:  # MOV SFR93,R3
            page = tag
            pc += 1
        elif opcode == 0x15 and body[pc] == 0x93:  # DEC SFR93
            page = (page - 1) & 255
            pc += 1
        elif opcode == 0x53 and body[pc] == 0x93:  # ANL SFR93,#imm
            page &= body[pc + 1]
            pc += 2
        elif opcode == 0x75 and body[pc] == 0x93:  # MOV SFR93,#imm
            page = body[pc + 1]
            pc += 2
        elif opcode == 0xE4:  # CLR A
            accumulator = 0
        elif opcode == 0x93:  # MOVC A,@A+DPTR
            access(3, False, (dptr + accumulator) & 0xFFFF)
        elif opcode in (0xE0, 0xF0):  # MOVX A,@DPTR / MOVX @DPTR,A
            access(2, opcode == 0xF0, dptr)
        elif opcode in (0xE7, 0xF7):  # MOV A,@R1 / MOV @R1,A
            access(1, opcode == 0xF7, address & 255)
        elif opcode in (0xE3, 0xF3):  # MOVX A,@R1 / MOVX @R1,A
            access(4, opcode == 0xF3, address & 255)
        else:
            raise AssertionError(f"unsupported instruction {opcode:#x} at {pc - 1:#x}")
    raise AssertionError("helper failed to return within 64 instructions")


def main():
    evidence = json.loads((HERE / "memory_evidence.json").read_text())
    raw = (REPO / evidence["source"]).read_bytes()
    assert hashlib.sha256(raw).hexdigest() == evidence["sha256"]
    body = raw[4:4 + evidence["body_length"]]
    windows = 0
    for routine in evidence["routines"]:
        for window in routine["windows"]:
            data = body[window["body_start"]:window["body_end_exclusive"]]
            assert data == bytes.fromhex(window["raw_hex"])
            assert hashlib.sha256(data).hexdigest() == window["sha256"]
            assert window["cpu_start"] == window["body_start"]
            assert window["file_start"] == window["body_start"] + 4
            windows += 1
    compiler = shutil.which("clang") or shutil.which("cc")
    assert compiler, "a C compiler is required"
    with tempfile.TemporaryDirectory(prefix="adt-pdx-memory-") as temp:
        work = Path(temp)
        harness = work / "memory_harness.c"
        harness.write_text(HARNESS)
        executable = work / "memory_harness"
        subprocess.run([compiler, "-std=c11", "-Wall", "-Wextra", "-Werror", "-pedantic",
                        "-I", str(HERE), str(harness), str(HERE / "pdx_memory.c"),
                        "-o", str(executable)], check=True)
        output = subprocess.check_output([str(executable)], text=True)
    cases = 0
    for line in output.splitlines():
        values = list(map(int, line.split()))
        mode, tag, initial_page, address, accumulator = values[:5]
        result, final_page, events = interpret(body, STARTS[mode], tag, address,
                                               accumulator, initial_page)
        expected = [result, final_page] + events
        assert values[5:] == expected, {"input": values[:5], "actual": values[5:], "expected": expected}
        cases += 1
    assert cases == 4 * 256 * 2 * 3
    print(json.dumps({"passed": True, "source_windows": windows,
                      "helpers": 4, "tag_values_per_helper": 256,
                      "initial_pages": 2, "addresses": 3,
                      "instruction_oracle_cases": cases,
                      "scope": "C callbacks versus original 8051 bytes; no hardware or physical paging inference"}, indent=2))


if __name__ == "__main__":
    main()
