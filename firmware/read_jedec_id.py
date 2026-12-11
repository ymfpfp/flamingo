#!/usr/bin/env python3
# /// script
# requires-python = ">=3.12"
# dependencies = ["spi-adapter==0.0.6"]
# ///
"""Read the W25Q32JV JEDEC ID through zapta/spi_adapter without changing flash.

Run with: uv run firmware/read_jedec_id.py --port /dev/cu.usbmodem...
See firmware/README.md for the wiring and shared-bus requirements.
"""

from __future__ import annotations

import argparse
from collections import Counter
from importlib.metadata import PackageNotFoundError, version
import sys
import time


EXPECTED_ID = bytes.fromhex("EF 40 16")
ID_TX = bytes.fromhex("9F 00 00 00")


def hex_bytes(data: bytes) -> str:
    return data.hex(" ").upper() or "(empty)"


def positive_int(value: str) -> int:
    number = int(value)
    if number < 1:
        raise argparse.ArgumentTypeError("Use a positive integer.")
    return number


def spi_speed(value: str) -> int:
    speed = int(value)
    if not 25_000 <= speed <= 4_000_000 or speed % 25_000:
        raise argparse.ArgumentTypeError(
            "Use 25000 through 4000000 Hz, in multiples of 25000."
        )
    return speed


def read_id(adapter, *, cs: int, speed: int, diagnose: bool = False) -> bytes:
    # One transaction keeps /CS low for the opcode and all three ID bytes.
    if diagnose:
        print(f"  TX requested: {hex_bytes(ID_TX)}", flush=True)
    started = time.perf_counter()
    response = adapter.send(
        b"\x9f", extra_bytes=3, cs=cs, mode=0, speed=speed, read=True
    )
    elapsed_ms = (time.perf_counter() - started) * 1000
    raw = None if response is None else bytes(response)
    if diagnose:
        print(f"  RX returned:  {hex_bytes(raw) if raw is not None else '(no response)'}", flush=True)
        print(f"  Host round-trip: {elapsed_ms:.2f} ms (not measured SPI timing)", flush=True)
    if raw is None:
        raise RuntimeError("The adapter returned no SPI response. This is not an all-zero flash ID.")
    if len(raw) != 4:
        raise RuntimeError(f"Expected four SPI response bytes, got {len(raw)}: {hex_bytes(raw)}.")
    if diagnose and raw == ID_TX:
        print("  RX equals TX. A loopback connection or MOSI/MISO coupling can produce this pattern.", flush=True)
        print("  This pattern alone does not establish the cause.", flush=True)
    # The first received byte overlaps the opcode and has no defined value.
    return raw[1:4]


def print_summary(ids: list[bytes]) -> None:
    if not ids:
        return
    matched = ids.count(EXPECTED_ID)
    counts = Counter(ids)
    print(f"Summary: {matched}/{len(ids)} completed reads match EF 40 16; {len(counts)} distinct ID(s).", flush=True)
    for jedec_id, count in counts.items():
        print(f"  {hex_bytes(jedec_id)}: {count} read(s)", flush=True)


def finish_id_reads(ids: list[bytes]) -> int:
    print_summary(ids)
    if len(set(ids)) != 1:
        print("FAIL: ID reads differ. The SPI path did not return a reliable ID.", file=sys.stderr)
        print("Changing values can result from contacts, signal integrity, or shared-bus contention.", file=sys.stderr)
        return 1
    if ids[0] == b"\x00\x00\x00":
        print("FAIL: All received ID bits are LOW (00 00 00).", file=sys.stderr)
        print("Possible causes include MISO held LOW, absent flash power, wiring, or shared-bus contention.", file=sys.stderr)
        print("This result does not prove a short or a failed flash.", file=sys.stderr)
        return 1
    if ids[0] == b"\xff\xff\xff":
        print("FAIL: All received ID bits are HIGH (FF FF FF).", file=sys.stderr)
        print("Possible causes include an undriven MISO input, inactive CS, wiring, or shared-bus contention.", file=sys.stderr)
        print("This result does not prove an absent or failed flash.", file=sys.stderr)
        return 1
    if ids[0] != EXPECTED_ID:
        print(f"FAIL: Stable unexpected ID {hex_bytes(ids[0])}. Expected EF 40 16 for W25Q32JVSSIQ.", file=sys.stderr)
        print("A different device or an incorrect SPI exchange can produce an unexpected ID.", file=sys.stderr)
        print("A repeated value alone does not prove valid flash communication.", file=sys.stderr)
        return 1

    print("PASS: All ID reads match EF 40 16 (W25Q32JVSSIQ).")
    print("  EF: Winbond manufacturer")
    print("  40: Winbond memory type")
    print("  16: 32 Mbit / 4 MiB capacity (2^22 bytes)")
    print("This ID identifies the device type. It is not a unique serial number or firmware version.")
    return 0


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        description="Read the flash JEDEC ID. No program or erase commands are sent.",
        epilog="See firmware/README.md for wiring and bridge SPI isolation.",
    )
    parser.add_argument("--port", help="Adapter serial port, such as /dev/cu.usbmodem1101 or COM7")
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--list-ports", action="store_true", help="List serial ports without opening them")
    modes.add_argument("--loopback", action="store_true", help="Test the adapter alone: disconnect the board and jumper GP19 to GP16")
    parser.add_argument("--cs", type=int, choices=range(4), default=0, help="Adapter CS index (default: 0)")
    parser.add_argument("--speed", type=spi_speed, default=100_000, help="SPI clock in Hz (default: 100000)")
    parser.add_argument("--reads", type=positive_int, default=3, help="Number of ID reads (default: 3)")
    parser.add_argument("--diagnose", action="store_true", help="Show adapter stages, expected wiring, and raw SPI bytes without extra SPI commands")
    args = parser.parse_args(argv)
    if not args.list_ports and not args.port:
        parser.error("Specify --port, or use --list-ports.")

    ids = []
    stage = "loading dependencies"
    try:
        if args.list_ports:
            from serial.tools.list_ports import comports

            ports = sorted(comports(), key=lambda port: port.device)
            for port in ports:
                print(f"{port.device}: {port.description}")
            if not ports:
                print("No serial ports found.")
            return 0

        if sys.version_info < (3, 12):
            print("Use Python 3.12 or newer, or run this script with uv run.", file=sys.stderr)
            return 2

        from spi_adapter import SpiAdapter

        print(f"Port: {args.port} | CS{args.cs} | mode 0 | {args.speed:,} Hz", flush=True)
        if args.diagnose:
            try:
                package_version = version("spi-adapter")
            except PackageNotFoundError:
                package_version = "unknown"
            print(f"Python: {sys.version.split()[0]} | spi-adapter: {package_version}", flush=True)
            print(f"Expected mapping for the included UF2: CS{args.cs}=GP{10 + args.cs}, CLK=GP18, MOSI=GP19, MISO=GP16.", flush=True)
            print("This mapping is not detected from the connected adapter.", flush=True)
        if args.loopback:
            print("Adapter-only loopback: disconnect all target-board wires; jumper Pico GP19 to GP16.", flush=True)
        else:
            print("Use board power, common GND, and an isolated or released bridge SPI bus.", flush=True)
            if args.diagnose:
                print("Board header: 2=GND, 4=CS_N, 5=CLK, 6=MOSI, 7=MISO. Leave Pico power outputs disconnected.", flush=True)
                print("RX byte 0 overlaps the opcode and is ignored. RX bytes 1-3 contain the ID.", flush=True)
                print("Diagnostics cannot measure voltages, physical waveforms, or bridge bus release.", flush=True)
        stage = "opening adapter (serial connection, echo handshake, and adapter info)"
        if args.diagnose:
            print(f"Stage: {stage}", flush=True)
        adapter = SpiAdapter(port=args.port)
        if args.diagnose:
            print("PASS: Host-to-adapter handshake. Target SPI operation is still unverified.", flush=True)
        if args.loopback:
            stage = "adapter SPI loopback"
            # Start with a read-only flash opcode; the test still requires the target disconnected.
            pattern = bytes.fromhex("9F A5 5A 00 FF")
            response = adapter.send(pattern, cs=args.cs, mode=0, speed=args.speed, read=True)
            if response is None or len(response) != len(pattern):
                raise RuntimeError("The adapter did not return five loopback response bytes.")
            print(f"Sent:     {pattern.hex(' ').upper()}")
            print(f"Received: {bytes(response).hex(' ').upper()}")
            if bytes(response) != pattern:
                print("FAIL: Adapter loopback did not match. Check the GP19-to-GP16 jumper.", file=sys.stderr)
                return 1
            print("PASS: Adapter SPI transmit/receive loopback matched all five bytes.")
            return 0
        for index in range(args.reads):
            stage = f"SPI read {index + 1}/{args.reads}"
            if args.diagnose:
                print(f"Stage: {stage}", flush=True)
            jedec_id = read_id(adapter, cs=args.cs, speed=args.speed, diagnose=args.diagnose)
            ids.append(jedec_id)
            print(f"Read {index + 1}/{args.reads}: {jedec_id.hex(' ').upper()}", flush=True)
            if index + 1 < args.reads:
                time.sleep(0.1)
    except ImportError as error:
        print(f"Missing dependency: {error}. Run this script with uv run.", file=sys.stderr)
        return 2
    except SyntaxError as error:
        print(f"The adapter package could not load: {error}. Use Python 3.12 or newer.", file=sys.stderr)
        return 2
    except (OSError, RuntimeError, AssertionError) as error:
        print_summary(ids)
        print(f"ERROR during {stage}: {type(error).__name__}: {error or '(no details)'}", file=sys.stderr)
        print("The adapter did not complete the requested exchange. No flash-ID conclusion is available for this attempt.", file=sys.stderr)
        if ids:
            print(f"Stopped after {len(ids)}/{args.reads} completed reads. Earlier results do not establish a complete pass.", file=sys.stderr)
        return 2

    return finish_id_reads(ids)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        sys.exit(130)
