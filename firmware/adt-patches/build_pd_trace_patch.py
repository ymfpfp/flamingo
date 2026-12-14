#!/usr/bin/env python3
"""Build an experimental post-response PD UART trace, without hardware access."""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import subprocess

import build_hddpc_patch as base


SOURCE_SHA256 = base.SOURCE_SHA256
TRACE_VERSION = bytes.fromhex("28 01 29 00 00 00")
TRACE_BASE = 0xE900
TRACE_LIMIT = 0xEC20
IDENTITY_ENTRY = 0xE900
ENTER_ENTRY = 0xEA00
IDENTITY_HOOK = 0xE172
ENTER_HOOK = 0x84F2
HELPER_SHA256 = "df46236d2bc3494717543d049ebf685ba38d3290f0b11de4ab3af60acc0b6b24"


def load_ihex(path: Path) -> dict[int, int]:
    """Read a bounded absolute Intel HEX helper; reject overlaps and extensions."""
    data = {}
    ended = False
    for line in path.read_text().splitlines():
        if not line.startswith(":") or ended:
            raise ValueError("Unexpected Intel HEX line or data after EOF.")
        try:
            record = bytes.fromhex(line[1:])
        except ValueError as error:
            raise ValueError("Invalid Intel HEX encoding.") from error
        if len(record) < 5 or len(record) != record[0] + 5 or sum(record) & 255:
            raise ValueError("Invalid Intel HEX length or checksum.")
        count, kind = record[0], record[3]
        address = int.from_bytes(record[1:3], "big")
        if kind == 1 and count == 0 and address == 0:
            ended = True
        elif kind == 0:
            for offset, value in enumerate(record[4:-1], address):
                if not TRACE_BASE <= offset < TRACE_LIMIT or offset in data:
                    raise ValueError("Helper byte outside the reviewed region, or duplicate address.")
                data[offset] = value
        else:
            raise ValueError("Only absolute data and EOF Intel HEX records are permitted.")
    if not ended or not data:
        raise ValueError("Incomplete or empty Intel HEX helper.")
    return data


def helper_blob(helper: dict[int, int]) -> bytes:
    if (not helper or any(type(address) is not int or not TRACE_BASE <= address < TRACE_LIMIT
                          or type(value) is not int or not 0 <= value <= 255
                          for address, value in helper.items())):
        raise ValueError("Helper must contain only bytes in the reviewed region.")
    blob = bytes(helper.get(address, 0) for address in range(TRACE_BASE, TRACE_LIMIT))
    if hashlib.sha256(blob).hexdigest() != HELPER_SHA256:
        raise ValueError("Helper SHA-256 differs from the reviewed trace instructions.")
    return blob


def build_trace(image: bytes, helper: dict[int, int]) -> bytes:
    """Retain version27's startup experiment and add two bank0 trace hooks."""
    # The base builder pins the complete original image, wrapper and GPIO/init
    # instructions. Do not accept an arbitrary existing version27 image.
    baseline = base.build_patch(image, initialize=True)
    original = image[4:-6]
    body = bytearray(baseline[4:-6])
    checks = ((IDENTITY_HOOK, bytes.fromhex("7F 01 22")),
              (ENTER_HOOK, bytes.fromhex("02 87 03")),
              (TRACE_BASE, bytes(TRACE_LIMIT - TRACE_BASE)),
              (0xE14D, bytes.fromhex("12 DF 80 EF 70 FA")),
              (0x84EF, bytes.fromhex("12 9D 67 02 87 03")),
              (0xE6C9, bytes.fromhex("90 C0 06 E0 54 1F")))
    for offset, expected in checks:
        if original[offset:offset + len(expected)] != expected:
            raise ValueError(f"Source instructions differ at body/CPU 0x{offset:04X}.")
    body[TRACE_BASE:TRACE_LIMIT] = helper_blob(helper)
    body[IDENTITY_HOOK:IDENTITY_HOOK + 3] = b"\x02" + IDENTITY_ENTRY.to_bytes(2, "big")
    body[ENTER_HOOK:ENTER_HOOK + 3] = b"\x02" + ENTER_ENTRY.to_bytes(2, "big")
    body[base.VERSION_OFFSET] = TRACE_VERSION[0]
    allowed = ({base.POWER_OFFSET, base.POWER_OFFSET + 1, base.VERSION_OFFSET,
                base.INITIALIZATION_BRANCH_OFFSET + 1}
               | set(range(IDENTITY_HOOK, IDENTITY_HOOK + 3))
               | set(range(ENTER_HOOK, ENTER_HOOK + 3))
               | set(range(TRACE_BASE, TRACE_LIMIT)))
    changed = {index for index, (old, new) in enumerate(zip(original, body)) if old != new}
    if len(body) != base.BODY_SIZE or not changed <= allowed:
        raise ValueError("Trace patch changed the original layout or an unreviewed byte.")
    return base.wrap_body(bytes(body))


def main(argv=None) -> int:
    root = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path,
                        default=root / "outputs/pdx-firmware-research-2026-12-08/firmware/AS_USB4_240129_00_00_00  PDX.bin")
    parser.add_argument("--out-dir", type=Path, default=Path(__file__).with_name("build-pd-trace"))
    args = parser.parse_args(argv)
    image = args.source.read_bytes()
    # Refuse an unreviewed source before running the assembler.
    if hashlib.sha256(image).hexdigest() != SOURCE_SHA256:
        raise ValueError("Source SHA-256 differs from the reviewed ADT PDX image.")
    args.out_dir.mkdir(parents=True, exist_ok=True)
    stem = args.out_dir.resolve() / "pd_trace"
    asm = Path(__file__).with_name("pd_trace.asm").resolve()
    subprocess.run(["sdas8051", "-plosgff", str(stem.with_suffix(".rel")), str(asm)], check=True)
    subprocess.run(["sdld", "-n", "-i", "-m", str(stem), str(stem.with_suffix(".rel"))], check=True)
    helper = load_ihex(stem.with_suffix(".ihx"))
    output = build_trace(image, helper)
    path = args.out_dir / "adt-pdx-pd-trace.bin"
    path.write_bytes(output)
    manifest = {
        "purpose": "Experimental post-response UART observation of Identity replies and handled Enter_USB requests",
        "source": str(args.source.resolve()), "source_sha256": SOURCE_SHA256,
        "base_profile": "version27 startup HDDPC and vendor initialization experiment",
        "output": str(path.resolve()), "output_sha256": hashlib.sha256(output).hexdigest(),
        "size_bytes": len(output), "body_bytes": base.BODY_SIZE,
        "raw_flash_address": "0x100", "expected_runtime_version": TRACE_VERSION.hex(" ").upper(),
        "version_is_a_diagnostic_marker_not_a_vendor_release": True,
        "hardware_accessed": False, "hardware_tested": False,
        "assembly": str(asm), "assembly_sha256": hashlib.sha256(asm.read_bytes()).hexdigest(),
        "helper_dense_region": "bank0 E900..EC1F", "helper_dense_sha256": HELPER_SHA256,
        "emitted_helper_bytes": len(helper),
        "hooks": [{"body_cpu_address": "E172", "original_hex": "7F 01 22", "patched_hex": "02 E9 00",
                   "point": "E14D reached its local E41C.0-clear completion point; restore state, MOV R7,1, RET"},
                  {"body_cpu_address": "84F2", "original_hex": "02 87 03", "patched_hex": "02 EA 00",
                   "point": "9D67 returned after handling Enter_USB; restore state, continue8703 before consumer advance"}],
        "body_offsets_changed": [f"0x{index:04X}" for index, (old, new) in enumerate(zip(image[4:-6], output[4:-6])) if old != new],
        "uart_records": {"I": {"payload_bytes": 30, "wire_characters": 74},
                         "E": {"payload_bytes": 11, "wire_characters": 36},
                         "format": "CR LF @PD28{kind}:uppercase-hex*CRC8 CR LF",
                         "crc": "polynomial07, initial0, kind ASCII byte followed by payload",
                         "baud": "inherited, received previously at921600 8N1"},
        "limits": [
            "The helper occupies statically reviewed zero padding. Computed uses, physical aliases and ROM copying are not independently measured.",
            "The original body length and serialized bank1 boundary remain unchanged.",
            "PD handling can run inside an interrupt. The trace masks EA and extends that handler while UART characters drain.",
            "At921600 8N1, a74-character Identity record takes at least0.803ms on the wire, excluding software overhead.",
            "UART polling aborts a record after8192 failed passes; its wall-clock timeout is uncalibrated.",
            "A stack-headroom or nonzero-page93 guard can omit a record. A wholly missing record has no sequence-number detection.",
            "No persistent capture RAM is reserved. Record bytes are read sequentially; hardware receive activity is not frozen.",
            "An Identity record proves only the buffer at the local TX-completion point. It does not prove GoodCRC, host acceptance, or actual wire contents.",
            "Enter_USB records describe the handled request and current local response; no physical USB speed is measured.",
            "This is an observation experiment, not a USB4 fix. It can change negotiation timing. Restore version27 for an uninstrumented control.",
        ],
    }
    (args.out_dir / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"Built {path}: {len(output):,} bytes; original bank layout retained.")
    print(f"SHA-256: {manifest['output_sha256']}")
    print("Expected runtime version: 280129_00_00_00 (diagnostic marker).")
    print("No hardware accessed. Use the UART capture script before cold boot.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
