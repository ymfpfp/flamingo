#!/usr/bin/env python3
"""Check SDCC address-space and UART bindings by executing emitted bytes offline."""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys


PORT = Path(__file__).resolve().parent
SRC = PORT.parent.parent / "src"
PROJECT = PORT.parents[3]
VENDOR = PROJECT / "outputs/pdx-firmware-research-2026-12-08/firmware/AS_USB4_240129_00_00_00  PDX.bin"
VENDOR_SHA256 = "8b441038aeaeee522a2c1325e74902322f5fb2bb3294779635d55f24c2ab5982"
BIT_ADDRESSES = (0xaf, 0xa8, 0xaa, 0xb8, 0xba)


def execute(command: list[str]) -> None:
    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode:
        raise RuntimeError(" ".join(command) + "\n" + result.stdout + result.stderr)


def compile_fixture(build: Path) -> tuple[bytes, dict[str, int]]:
    sdcc, makebin = shutil.which("sdcc"), shutil.which("makebin")
    if sdcc is None or makebin is None:
        raise RuntimeError("Install SDCC and makebin before running the offline port checks.")
    build.mkdir(parents=True, exist_ok=True)
    flags = [sdcc, "-mmcs51", "--model-small", "--stack-auto", "--std-sdcc11",
             "--opt-code-size", "-DPDX_TARGET_SDCC", "-I" + str(SRC)]
    objects = []
    for source in (PORT / "tests/binding_probe.c", PORT / "platform_sdcc.c", SRC / "uart.c"):
        output = build / (source.stem + ".rel")
        execute(flags + ["-c", str(source), "-o", str(output)])
        objects.append(str(output))
    target = build / "binding-probe"
    execute(flags + ["--code-loc", "0x0000", "--code-size", "0x8000", "--iram-size", "0x100"]
            + objects + ["-o", str(target.with_suffix(".ihx"))])
    execute([makebin, "-p", str(target.with_suffix(".ihx")), str(target.with_suffix(".bin"))])
    symbols = {name: int(address, 16) for address, name in re.findall(
        r"^C:\s+([0-9A-Fa-f]+)\s+(_\w+)", target.with_suffix(".map").read_text(), re.M)}
    required = {"_binding_check_ram", "_binding_check_mmio", "_binding_interrupts_clear",
                "_binding_interrupts_set", "_uart_initialize"}
    if not required <= symbols.keys():
        raise RuntimeError("The linked fixture is missing required function symbols.")
    body = target.with_suffix(".bin").read_bytes()
    if not body or len(body) > 0x8000:
        raise RuntimeError("The offline fixture exceeds the first 32 KiB code window.")
    return body, symbols


class Machine:
    """Bounded 8051 instructions used by the linked fixture and vendor UART.

    SFR, IDATA and XDATA remain separate. Unknown instructions fail the check.
    This models neither clock timing nor asynchronous interrupts/peripherals.
    """

    def __init__(self, body: bytes, seed: int, memory: dict[int, int]):
        self.body = body
        self.idata = bytearray((73 * index + seed) & 255 for index in range(256))
        self.sfr = bytearray((151 * index + seed) & 255 for index in range(256))
        self.sfr[0xd0] &= 0xe7  # The target contract requires register bank zero.
        self.sfr[0x93] = 0     # Ordinary RAM/MMIO bindings require page zero.
        self.sfr[0x96] = 0
        self.sfr[0x81] = 0x90  # Modeled caller stack, not a proposed boot layout.
        self.memory = dict(memory)
        self.events: list[tuple[str, int, int]] = []
        self.bit_events: list[tuple[int, int]] = []
        self.max_sp = 0x90
        self.accumulator = self.sfr[0xe0]

    def direct(self, address: int) -> int:
        return self.idata[address] if address < 128 else self.sfr[address]

    def store(self, address: int, value: int) -> None:
        if address == 0xe0:
            self.accumulator = value
        else:
            (self.idata if address < 128 else self.sfr)[address] = value & 255

    def register(self, number: int) -> int:
        return ((self.sfr[0xd0] >> 3) & 3) * 8 + number

    @property
    def accumulator(self) -> int:
        return self.sfr[0xe0]

    @accumulator.setter
    def accumulator(self, value: int) -> None:
        value &= 255
        self.sfr[0xe0] = value
        self.sfr[0xd0] = (self.sfr[0xd0] & 0xfe) | (bin(value).count("1") & 1)

    @property
    def dptr(self) -> int:
        return (self.sfr[0x83] << 8) | self.sfr[0x82]

    @dptr.setter
    def dptr(self, value: int) -> None:
        self.sfr[0x83], self.sfr[0x82] = (value >> 8) & 255, value & 255

    def push(self, value: int) -> None:
        if self.sfr[0x81] == 255:
            raise AssertionError("The modeled caller stack overflowed IDATA.")
        self.sfr[0x81] += 1
        self.idata[self.sfr[0x81]] = value
        self.max_sp = max(self.max_sp, self.sfr[0x81])

    def pop(self) -> int:
        value = self.idata[self.sfr[0x81]]
        self.sfr[0x81] -= 1
        return value

    def add(self, value: int, carry: int = 0) -> None:
        before = self.accumulator
        total = before + value + carry
        result = total & 255
        flags = ((0x80 if total > 255 else 0)
                 | (0x40 if (before & 15) + (value & 15) + carry > 15 else 0)
                 | (0x04 if (~(before ^ value) & (before ^ result) & 0x80) else 0))
        self.sfr[0xd0] = (self.sfr[0xd0] & ~0xc4) | flags
        self.accumulator = result

    def run(self, entry: int) -> None:
        self.push(255)
        self.push(255)
        pc = entry
        for _ in range(2000):
            if pc == 0xffff:
                if self.sfr[0x81] != 0x90:
                    raise AssertionError("The fixture did not restore its caller stack.")
                return
            site = pc
            opcode = self.body[pc]
            pc += 1

            def byte() -> int:
                nonlocal pc
                value = self.body[pc]
                pc += 1
                return value

            if opcode in (0x02, 0x12):
                target = (byte() << 8) | byte()
                if opcode == 0x12:
                    self.push(pc & 255)
                    self.push(pc >> 8)
                pc = target
            elif opcode == 0x22:
                pc = (self.pop() << 8) | self.pop()
            elif opcode == 0x90:
                self.dptr = (byte() << 8) | byte()
            elif opcode == 0x74:
                self.accumulator = byte()
            elif opcode == 0x75:
                address, value = byte(), byte()
                self.store(address, value)
            elif opcode == 0x85:
                source, destination = byte(), byte()
                self.store(destination, self.direct(source))
            elif opcode == 0xe5:
                self.accumulator = self.direct(byte())
            elif opcode == 0xf5:
                self.store(byte(), self.accumulator)
            elif 0x78 <= opcode <= 0x7f:
                self.idata[self.register(opcode & 7)] = byte()
            elif 0xa8 <= opcode <= 0xaf:
                self.idata[self.register(opcode & 7)] = self.direct(byte())
            elif 0x88 <= opcode <= 0x8f:
                self.store(byte(), self.idata[self.register(opcode & 7)])
            elif 0xe8 <= opcode <= 0xef:
                self.accumulator = self.idata[self.register(opcode & 7)]
            elif 0xf8 <= opcode <= 0xff:
                self.idata[self.register(opcode & 7)] = self.accumulator
            elif opcode in (0xe6, 0xe7):
                self.accumulator = self.idata[self.idata[self.register(opcode & 1)]]
            elif opcode in (0xf6, 0xf7):
                self.idata[self.idata[self.register(opcode & 1)]] = self.accumulator
            elif opcode in (0x86, 0x87):
                self.store(byte(), self.idata[self.idata[self.register(opcode & 1)]])
            elif opcode in (0xa6, 0xa7):
                self.idata[self.idata[self.register(opcode & 1)]] = self.direct(byte())
            elif opcode in (0x04, 0x14):
                self.accumulator += 1 if opcode == 0x04 else -1
            elif opcode in (0x05, 0x15):
                address = byte()
                self.store(address, self.direct(address) + (1 if opcode == 0x05 else -1))
            elif 0x08 <= opcode <= 0x0f or 0x18 <= opcode <= 0x1f:
                address = self.register(opcode & 7)
                self.idata[address] = (self.idata[address] + (1 if opcode < 0x10 else -1)) & 255
            elif opcode in (0x24, 0x34):
                self.add(byte(), ((self.sfr[0xd0] >> 7) & 1) if opcode == 0x34 else 0)
            elif opcode == 0x25:
                self.add(self.direct(byte()))
            elif 0x28 <= opcode <= 0x2f:
                self.add(self.idata[self.register(opcode & 7)])
            elif opcode in (0x44, 0x54, 0x64):
                value = byte()
                self.accumulator = (self.accumulator | value if opcode == 0x44 else
                                    self.accumulator & value if opcode == 0x54 else
                                    self.accumulator ^ value)
            elif opcode == 0xe4:
                self.accumulator = 0
            elif opcode == 0xa3:
                self.dptr = (self.dptr + 1) & 65535
            elif opcode in (0xc0, 0xd0):
                address = byte()
                if opcode == 0xc0:
                    self.push(self.direct(address))
                else:
                    self.store(address, self.pop())
            elif opcode in (0xc2, 0xd2):
                bit = byte()
                address = (bit & 0xf8) if bit >= 128 else 0x20 + (bit >> 3)
                mask = 1 << (bit & 7)
                self.store(address, ((self.direct(address) | mask) if opcode == 0xd2
                                     else (self.direct(address) & ~mask)))
                self.bit_events.append((bit, int(opcode == 0xd2)))
            elif opcode in (0xe0, 0xf0):
                if self.sfr[0x93] != 0:
                    raise AssertionError("Ordinary MMIO/XDATA binding changed the page-zero contract.")
                if opcode == 0xe0:
                    value = self.memory.get(self.dptr, 0)
                    self.events.append(("read", self.dptr, value))
                    self.accumulator = value
                else:
                    self.memory[self.dptr] = self.accumulator
                    self.events.append(("write", self.dptr, self.accumulator))
            elif opcode == 0x00:
                pass
            else:
                raise AssertionError(f"Unsupported opcode {opcode:02X} at CPU {site:04X}.")
        raise AssertionError("A fixture function exceeded its instruction bound.")


def check_bindings(body: bytes, symbols: dict[str, int]) -> dict:
    vendor = VENDOR.read_bytes()
    if hashlib.sha256(vendor).hexdigest() != VENDOR_SHA256:
        raise RuntimeError("The original PDX image differs from the reviewed UART evidence.")
    original = vendor[4:-6]
    max_sp = 0
    for seed in range(256):
        ram = Machine(body, seed, {0x006a: seed ^ 0xa5, 0x006b: seed ^ 0x5a})
        ram.idata[0x6a] = seed
        upper_value, sfr_e1, sfr_e2 = ram.idata[0xe2], ram.sfr[0xe1], ram.sfr[0xe2]
        ram.run(symbols["_binding_check_ram"])
        assert ram.events == [("write", 0x006a, seed), ("read", 0x006b, seed ^ 0x5a)]
        assert ram.idata[0x6a] == seed and ram.idata[0x6b] == seed ^ 0x5a
        assert ram.idata[0xe1] == upper_value
        assert (ram.sfr[0xe1], ram.sfr[0xe2]) == (sfr_e1, sfr_e2)

        mmio = Machine(body, seed, {0xc656: seed ^ 0x5a, 0xc650: seed ^ 0xa5})
        mmio.idata[0x6a] = seed
        mmio.run(symbols["_binding_check_mmio"])
        assert mmio.events == [("write", 0xc656, seed), ("read", 0xc650, seed ^ 0xa5)]
        assert mmio.idata[0x6a] == seed and mmio.idata[0x6b] == seed ^ 0xa5

        for enabled, label in ((0, "_binding_interrupts_clear"), (1, "_binding_interrupts_set")):
            bits = Machine(body, seed, {})
            before_ie, before_ip = bits.sfr[0xa8], bits.sfr[0xb8]
            bits.run(symbols[label])
            assert bits.bit_events == [(address, enabled) for address in BIT_ADDRESSES]
            assert bits.sfr[0xa8] == ((before_ie | 0x85) if enabled else (before_ie & ~0x85))
            assert bits.sfr[0xb8] == ((before_ip | 0x05) if enabled else (before_ip & ~0x05))
            assert not bits.events
            max_sp = max(max_sp, bits.max_sp)

        memory = {0xc004: seed, 0xc007: (73 * seed + 19) & 255,
                  0xca2e: (151 * seed + 79) & 255}
        actual = Machine(body, seed, memory)
        expected = Machine(original, seed, memory)
        actual.run(symbols["_uart_initialize"])
        expected.run(0xe4e1)
        assert actual.events == expected.events and len(actual.events) == 6
        assert actual.memory == expected.memory
        assert not actual.bit_events
        max_sp = max(max_sp, ram.max_sp, mmio.max_sp, actual.max_sp)

    return {
        "passed": True,
        "initial_register_states": 256,
        "function_cases": 1280,
        "checks": ["separate volatile XDATA and IDATA, including upper IDATA versus SFRs",
                   "HAL read/write calling convention",
                   "all five IE/IP bit bindings with unrelated bits preserved",
                   "reviewed UART initialization matches original E4E1 MMIO order and masks"],
        "fixture_body_bytes": len(body),
        "fixture_body_sha256": hashlib.sha256(body).hexdigest(),
        "modeled_caller_initial_sp": "0x90",
        "maximum_modeled_sp": f"0x{max_sp:02X}",
        "limits": ["Offline linked fixture only; no flash wrapper or hardware access.",
                   "No reset path, linker RAM reservation, interrupt handler, code banking, timing, USB or PCIe behavior is established.",
                   "Ordinary bindings require SFR93 page zero and PSW register bank zero."],
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", type=Path, default=PORT / "build/checks")
    args = parser.parse_args()
    try:
        if not __debug__:
            raise RuntimeError("Run the verifier without Python optimization so its checks remain active.")
        body, symbols = compile_fixture(args.build_dir)
        report = check_bindings(body, symbols)
    except (OSError, RuntimeError, AssertionError, IndexError) as error:
        report = {"passed": False, "error": str(error)}
    args.build_dir.mkdir(parents=True, exist_ok=True)
    (args.build_dir / "binding-verification.json").write_text(json.dumps(report, indent=2) + "\n")
    print(json.dumps(report, indent=2))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    sys.exit(main())
