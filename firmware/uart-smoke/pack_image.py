#!/usr/bin/env python3
"""Package a standalone SDCC diagnostic image, without hardware access."""

import argparse
import hashlib
import json
from pathlib import Path
import struct
import zlib


def wrap_body(body: bytes) -> bytes:
    if not body or len(body) > 0xffffffff:
        raise ValueError("The firmware body must contain 1 through 4294967295 bytes.")
    return (struct.pack("<I", len(body)) + body + b"\xa5"
            + bytes([sum(body) & 0xff]) + struct.pack("<I", zlib.crc32(body)))


def validate_smoke_body(body: bytes) -> int:
    if not 3 <= len(body) <= 0x8000:
        raise ValueError("The UART test must fit in the first 32 KiB code window.")
    if body[0] != 0x02:
        raise ValueError("Expected an 8051 LJMP reset vector at CPU address zero.")
    entry = int.from_bytes(body[1:3], "big")
    if not 3 <= entry < len(body):
        raise ValueError("The reset vector points outside the supplied startup code.")
    return entry


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--body", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("--manifest", required=True, type=Path)
    parser.add_argument("--profile", choices=("uart-smoke", "power-probe"), default="uart-smoke")
    args = parser.parse_args()
    body = args.body.read_bytes()
    entry = validate_smoke_body(body)
    wrapped = wrap_body(body)
    args.output.write_bytes(wrapped)
    is_power_probe = args.profile == "power-probe"
    source_name = "power_probe.c" if is_power_probe else "main.c"
    manifest = {
        "purpose": ("Standalone SDCC presence and HDDPC power test; no USB or PCIe initialization"
                    if is_power_probe else "Standalone SDCC UART boot test; no USB or PCIe initialization"),
        "profile": args.profile,
        "hardware_tested": False,
        "source_file": source_name,
        "source_sha256": hashlib.sha256(Path(__file__).with_name(source_name).read_bytes()).hexdigest(),
        "body_bytes": len(body),
        "body_sha256": hashlib.sha256(body).hexdigest(),
        "reset_target_cpu_address": entry,
        "wrapped_bytes": len(wrapped),
        "wrapped_sha256": hashlib.sha256(wrapped).hexdigest(),
        "wrapper": "LE32 body length + body + A5 + sum8(body) + LE32 CRC32(body)",
        "raw_flash_address": "0x100",
        "uart_baud": "Inherited; 921600 8N1 received successfully with the UART v2 image; no divisor write",
        "revision": 1 if is_power_probe else 2,
        "transmit_strategy": "Direct C001 writes with software pacing; UART status never gates transmission",
        "banner": "FLAMINGO SDCC POWER PROBE v1" if is_power_probe else "FLAMINGO SDCC UART TEST v2",
    }
    if is_power_probe:
        manifest["power_operations_once_per_boot"] = [
            "C656 &= DF", "C65B |= 20", "C62D = (C62D & E0) | 07",
            "C656 |= 20", "C65B |= 20",
        ]
        manifest["power_limits"] = (
            "Selected vendor register effects only. No second output or connection cleanup. "
            "Readback does not establish pin level, slot voltage, or a PCIe link."
        )
    args.manifest.write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"Built {args.output}: {len(wrapped)} bytes; body {len(body)} bytes.")
    print(f"Reset: CPU 0x0000 -> 0x{entry:04X}; code remains below 0x8000.")
    print(f"SHA-256: {manifest['wrapped_sha256']}")
    print("Compilation and packaging complete. Boot and UART output require a board test.")


if __name__ == "__main__":
    main()
