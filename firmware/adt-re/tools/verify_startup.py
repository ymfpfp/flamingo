#!/usr/bin/env python3
"""Compare readable startup C with initialization records in the PDX binary."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
REPO = ROOT.parents[1]

HARNESS = r'''
#include "startup.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned char code[65536], idata[256];
static unsigned char read_code(void *context, unsigned short address)
{ (void)context; return code[address]; }
static unsigned char read_idata(void *context, unsigned char address)
{ (void)context; return idata[address]; }
static void write_idata(void *context, unsigned char address, unsigned char value)
{ (void)context; idata[address] = value; printf("I %u %u\n", address, value); }
static void write_xdata(void *context, unsigned short address, unsigned char value)
{ (void)context; printf("X %u %u\n", address, value); }
static void write_indirect(void *context, unsigned char address, unsigned char value)
{ (void)context; printf("P %u %u\n", address, value); }
static void write_generic(void *context, unsigned char tag,
                           unsigned short address, unsigned char value)
{ (void)context; printf("G %u %u %u\n", tag, address, value); }
static void write_sfr(void *context, unsigned char address, unsigned char value)
{ (void)context; printf("S %u %u\n", address, value); }
void firmware_main(void) { puts("M"); }

int main(int argc, char **argv)
{
    if (argc != 4) return 2;
    FILE *input = fopen(argv[2], "rb");
    if (!input) return 3;
    if (fread(code, 1, sizeof code, input) != sizeof code) return 4;
    fclose(input);
    for (unsigned address = 0; address < 256; ++address)
        idata[address] = (unsigned char)(address ^ 0xa5u);
    struct firmware_startup_bus bus = {
        NULL, read_code, read_idata, write_idata, write_xdata,
        write_indirect, write_generic, write_sfr
    };
    if (!strcmp(argv[1], "compiled")) firmware_initialize_runtime(&bus);
    else if (!strcmp(argv[1], "reset")) firmware_reset(&bus);
    else firmware_apply_initialization_stream(&bus, (unsigned short)strtoul(argv[3], NULL, 0));
    return 0;
}
'''


def interpret_binary_initializers(code: bytes, cursor: int) -> list[str]:
    """Independent record decoder derived from the original instruction paths.

    This treats the length as an integer field instead of reproducing the C
    implementation's nested DJNZ arithmetic. It preserves memory-space and
    write-order differences, including the shortened IDATA/bit/indirect paths.
    """
    idata = [address ^ 0xA5 for address in range(256)]
    operations = []

    def read():
        nonlocal cursor
        value = code[cursor]
        cursor = (cursor + 1) & 0xFFFF
        return value

    for _ in range(100):
        header = read()
        if not header:
            return operations
        extended = bool(header & 0x20)
        if extended:
            encoded_length = ((header & 0x1F) << 8) | read()
            length = encoded_length or 65536
        else:
            encoded_length = header & 0x1F
            length = encoded_length or 256

        if header & 0xE0 == 0xE0:
            tag = read()
            address = (read() << 8) | read()
            for _ in range(length):
                operations.append(f"G {tag} {address} {read()}")
                address = (address + 1) & 0xFFFF
        elif header & 0xC0 == 0x40:
            address = (read() << 8) | read()
            for _ in range(length):
                operations.append(f"X {address} {read()}")
                address = (address + 1) & 0xFFFF
        elif header & 0xC0 == 0xC0:
            length = (encoded_length & 0xFF) or 256
            for _ in range(length):
                descriptor = read()
                bit_address = descriptor & 0x7F
                address = 0x20 + bit_address // 8
                mask = 1 << (bit_address % 8)
                if descriptor & 0x80:
                    idata[address] |= mask
                else:
                    idata[address] &= ~mask
                operations.append(f"I {address} {idata[address]}")
        else:
            length = (encoded_length & 0xFF) or 256
            address = read()
            kind = "P" if header & 0x80 else "I"
            for _ in range(length):
                value = read()
                operations.append(f"{kind} {address} {value}")
                if kind == "I":
                    idata[address] = value
                address = (address + 1) & 0xFF
    raise AssertionError("fixture has too many initialization records")


def main():
    evidence = json.loads((ROOT / "src/startup_evidence.json").read_text())
    image = (REPO / evidence["source"]).read_bytes()
    assert hashlib.sha256(image).hexdigest() == evidence["sha256"]
    body = image[4:-6]
    for routine in evidence["routines"]:
        start, end = routine["body_start"], routine["body_end_exclusive"]
        assert body[start:end] == bytes.fromhex(routine["raw_hex"])
    stream = evidence["initializer_stream"]
    assert hashlib.sha256(body[stream["body_start"]:stream["body_end_exclusive"]]).hexdigest() == stream["sha256"]
    for record in stream["records"]:
        start, length = record["payload_body_start"], record["length"]
        assert hashlib.sha256(body[start:start+length]).hexdigest() == record["payload_sha256"]

    compiler = shutil.which("clang") or shutil.which("cc")
    if not compiler:
        raise SystemExit("A C11 compiler is required")
    cases = 0
    with tempfile.TemporaryDirectory(prefix="pdx-startup-") as directory:
        temp = Path(directory)
        (temp / "harness.c").write_text(HARNESS)
        executable = temp / "startup-check"
        subprocess.run([compiler, "-std=c11", "-Wall", "-Wextra", "-Werror",
                        "-I", str(ROOT / "src"), str(temp / "harness.c"),
                        str(ROOT / "src/startup.c"), "-o", str(executable)], check=True)

        def run(code, address, mode="stream"):
            nonlocal cases
            binary = temp / "code.bin"
            binary.write_bytes(code)
            result = subprocess.run([str(executable), mode, str(binary), str(address)],
                                    capture_output=True, text=True, check=True, timeout=10)
            cases += 1
            return result.stdout.splitlines()

        code = body[:65536].ljust(65536, b"\0")
        expected = interpret_binary_initializers(code, 0x062F)
        assert run(code, 0x062F) == expected
        assert run(code, 0x062F, "compiled") == expected
        reset_prefix = [f"I {address} 0" for address in range(255, 0, -1)]
        reset_prefix.extend(["S 129 114", "I 8 10", "S 150 0"])
        assert run(code, 0x062F, "reset") == reset_prefix + expected + ["M"]

        def check_stream(data, address=0x1000):
            contents = bytearray(65536)
            for index, value in enumerate(data):
                contents[(address + index) & 0xFFFF] = value
            assert run(contents, address) == interpret_binary_initializers(contents, address)

        # Separate address spaces, wrapping pointers, and all 128 bit locations.
        check_stream(bytes([0x03, 0xFE, 0x11, 0x22, 0x33, 0]))
        check_stream(bytes([0x83, 0xFE, 0x11, 0x22, 0x33, 0]))
        check_stream(bytes([0x43, 0xFF, 0xFE, 0x11, 0x22, 0x33, 0]))
        for descriptor in range(256):
            check_stream(bytes([0xC1, descriptor, 0]))

        # R7=0 means 256 writes. Extended counts only affect DPTR/generic paths.
        payload = bytes(range(256))
        check_stream(bytes([0x80, 0x80]) + payload + b"\0")
        check_stream(bytes([0xC0]) + payload + b"\0")
        check_stream(bytes([0x21, 2, 0xFE, 0x11, 0x22, 0]))
        check_stream(bytes([0xA1, 2, 0xFE, 0x11, 0x22, 0]))
        check_stream(bytes([0x61, 2, 0xFF, 0x80]) + payload + b"\x55\xaa\0")
        check_stream(bytes([0x62, 0, 0xFF, 0x80]) + payload * 2 + b"\0")
        for tag in (0, 1, 2, 0x7F, 0x80, 0xFD, 0xFE, 0xFF):
            check_stream(bytes([0xE0, 3, tag, 0xFF, 0xFE, 0x11, 0x22, 0x33, 0]))
        check_stream(bytes([0xE1, 2, 1, 0xFF, 0x80]) + payload + b"\x55\xaa\0")
        check_stream(bytes([0x43, 0x12, 0x34, 1, 2, 3, 0]), 0xFFFC)

    report = {"passed": True, "source_windows": len(evidence["routines"]),
              "initialization_records": len(stream["records"]),
              "actual_xdata_writes": len(expected), "behavior_cases": cases,
              "scope": "Original initializer records versus named C data and exact stream decoder; CPU call-stack temporaries excluded"}
    print(json.dumps(report, indent=2))


if __name__ == "__main__":
    main()
