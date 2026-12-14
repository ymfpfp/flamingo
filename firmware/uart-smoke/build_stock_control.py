#!/usr/bin/env python3
"""Build a byte-checked ADT boot/UART control image. No hardware access."""

import argparse
import hashlib
import json
from pathlib import Path

from pack_image import wrap_body


SOURCE_SHA256 = "8b441038aeaeee522a2c1325e74902322f5fb2bb3294779635d55f24c2ab5982"
BODY_SIZE = 98006
UART_OFFSET = 0xe4e1
VERSION_OFFSET = 0x4cb4
ORIGINAL_UART = bytes.fromhex(
    "90 c0 04 e0 54 fd 44 02 f0 90 c0 07 e0 54 f7 f0 "
    "90 ca 2e e0 54 fe 44 01 f0 22"
)
PATCHED_UART = bytes.fromhex(
    "90 c0 04 e0 44 02 f0 90 c0 07 e0 54 f7 f0 "
    "90 ca 2e e0 44 01 f0 74 55 02 53 88"
)
UART_TAIL_OFFSET = 0x5388
UART_TAIL = bytes.fromhex("90 c0 01 f0 22")
EXPECTED_VERSION = bytes.fromhex("25 01 29 00 00 00")


def build_control(image: bytes) -> bytes:
    if hashlib.sha256(image).hexdigest() != SOURCE_SHA256:
        raise ValueError("Source SHA-256 differs from the reviewed ADT PDX image.")
    length = int.from_bytes(image[:4], "little")
    body = bytearray(image[4:-6])
    if length != BODY_SIZE or len(body) != length or wrap_body(bytes(body)) != image:
        raise ValueError("The source body length or integrity wrapper differs from the reviewed image.")
    checks = (
        (UART_OFFSET, ORIGINAL_UART),
        (UART_TAIL_OFFSET, UART_TAIL),
        (0x4b81, bytes.fromhex("12 04 b2 12 04 b7 12 4c b0")),
        (0x04b2, bytes.fromhex("90 e4 e1 61 00")),
        (0x4cb0, bytes.fromhex("90 07 f0 74 24 f0")),
    )
    for offset, expected in checks:
        if body[offset:offset + len(expected)] != expected:
            raise ValueError(f"Source instructions differ at body/CPU 0x{offset:04X}.")
    if len(PATCHED_UART) != len(ORIGINAL_UART):
        raise ValueError("The UART patch must preserve its original function length.")

    # Remove two redundant AND masks, preserving all three RMW results and
    # their order. The five reclaimed bytes load 'U' and tail-jump to the
    # existing shared-code UART write/RET sequence at 5388. No code is moved.
    body[UART_OFFSET:UART_OFFSET + len(ORIGINAL_UART)] = PATCHED_UART
    # This is an execution marker, not a vendor firmware release identifier.
    body[VERSION_OFFSET] = EXPECTED_VERSION[0]
    allowed = set(range(UART_OFFSET, UART_OFFSET + len(ORIGINAL_UART))) | {VERSION_OFFSET}
    changed = {index for index, (old, new) in enumerate(zip(image[4:-6], body)) if old != new}
    if not changed <= allowed or len(body) != length:
        raise ValueError("The patch changed bytes outside its two reviewed windows.")
    return wrap_body(bytes(body))


def main() -> None:
    root = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path,
                        default=root / "outputs/pdx-firmware-research-2026-12-08/firmware/AS_USB4_240129_00_00_00  PDX.bin")
    parser.add_argument("--out-dir", type=Path, default=Path(__file__).with_name("build-stock-control"))
    args = parser.parse_args()
    original = args.source.read_bytes()
    patched = build_control(original)
    args.out_dir.mkdir(parents=True, exist_ok=True)
    output = args.out_dir / "stock-uart-control.bin"
    output.write_bytes(patched)
    changes = [index for index, (old, new) in enumerate(zip(original[4:-6], patched[4:-6])) if old != new]
    manifest = {
        "purpose": "Original ADT boot path with one UART U and a USB-visible execution marker",
        "source": str(args.source.resolve()), "source_sha256": SOURCE_SHA256,
        "output": str(output.resolve()), "output_sha256": hashlib.sha256(patched).hexdigest(),
        "size_bytes": len(patched), "body_bytes": BODY_SIZE, "hardware_tested": False,
        "raw_flash_address": "0x100", "expected_runtime_version": EXPECTED_VERSION.hex(" ").upper(),
        "version_is_a_diagnostic_marker_not_a_vendor_release": True,
        "body_offsets_changed": [f"0x{offset:04X}" for offset in changes],
        "patches": [
            {"body_start": "0xE4E1", "length": len(ORIGINAL_UART),
             "original_hex": ORIGINAL_UART.hex(" "), "patched_hex": PATCHED_UART.hex(" "),
             "effect": "Preserve UART setup, then send one U through existing 5388 write/RET."},
            {"body_start": "0x4CB4", "length": 1, "original_hex": "24", "patched_hex": "25",
             "effect": "Set the first reported runtime version byte to 25."},
        ],
        "limits": ["The UART marker is transient; open the receiver before cold boot.",
                   "Expected USB behavior is based on retaining the original boot path; board validation is pending.",
                   "No baud divisor, slot power, or configuration fields are changed."],
    }
    (args.out_dir / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"Built {output}: {len(patched):,} bytes; original body and bank layout retained.")
    print(f"SHA-256: {manifest['output_sha256']}")
    print("Expected USB version bytes: 25 01 29 00 00 00 (diagnostic marker).")
    print("Expected UART output: one U during UART setup; receive before cold boot.")


if __name__ == "__main__":
    main()
