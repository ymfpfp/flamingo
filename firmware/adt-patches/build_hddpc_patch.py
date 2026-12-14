#!/usr/bin/env python3
"""Build reviewed ADT PDX startup experiments without hardware access."""

import argparse
import hashlib
import json
from pathlib import Path
import struct
import zlib


SOURCE_SHA256 = "8b441038aeaeee522a2c1325e74902322f5fb2bb3294779635d55f24c2ab5982"
BODY_SIZE = 98006
GPIO_OFFSET = 0x5196
POWER_OFFSET = 0x51a3
VERSION_OFFSET = 0x4cb4
EXPECTED_VERSION = bytes.fromhex("26 01 29 00 00 00")
INIT_PATCH_VERSION = bytes.fromhex("27 01 29 00 00 00")
INITIALIZATION_BRANCH_OFFSET = 0x2047
ORIGINAL_INITIALIZATION_BRANCH = bytes.fromhex("70 08")
PATCHED_INITIALIZATION_BRANCH = bytes.fromhex("70 00")
ENABLE_GATE_OFFSET = 0x2034
ORIGINAL_ENABLE_GATE = bytes.fromhex(
    "90 0b 27 e0 70 03 02 20 c5 90 0a 89 e0 70 2a "
    "90 0b 2d e0 70 08 90 0a 2a e0 64 04 60 08 "
    "90 0a 89 74 02 f0 80 14 90 0a 89 74 01 f0 e4 "
    "90 0b 8a f0 90 00 02 74 ff f0 12 04 da"
)
ORIGINAL_GPIO = bytes.fromhex(
    "90 c6 5b e0 54 f7 44 08 f0 "
    "90 c6 56 e0 54 df f0 "
    "90 c6 5b e0 54 df 44 20 f0 "
    "90 c6 2d e0 54 e0 44 07 f0 "
    "90 c6 57 e0 54 fb f0 "
    "90 c6 5c e0 54 fb 44 04 f0 "
    "90 c6 32 e0 54 e0 f0 22"
)
_power_index = POWER_OFFSET - GPIO_OFFSET
PATCHED_GPIO = (ORIGINAL_GPIO[:_power_index] + bytes.fromhex("44 20")
                + ORIGINAL_GPIO[_power_index + 2:])
ORIGINAL_VERSION_WRITER = bytes.fromhex(
    "90 07 f0 74 24 f0 a3 74 01 f0 a3 74 29 f0 a3 e4 f0 a3 f0 a3 f0"
)


def wrap_body(body: bytes) -> bytes:
    return (struct.pack("<I", len(body)) + body + b"\xa5"
            + bytes([sum(body) & 0xff]) + struct.pack("<I", zlib.crc32(body)))


def build_patch(image: bytes, *, initialize: bool = False) -> bytes:
    """Set startup HDDPC, optionally select the original initialization path."""
    if hashlib.sha256(image).hexdigest() != SOURCE_SHA256:
        raise ValueError("Source SHA-256 differs from the reviewed ADT PDX image.")
    body = bytearray(image[4:-6])
    if (len(image) != BODY_SIZE + 10 or len(body) != BODY_SIZE
            or int.from_bytes(image[:4], "little") != BODY_SIZE
            or wrap_body(bytes(body)) != image):
        raise ValueError("The source body length or integrity wrapper is invalid.")

    checks = [
        (GPIO_OFFSET, ORIGINAL_GPIO),
        (0x4cb0, ORIGINAL_VERSION_WRITER),
        (0x1ff2, bytes.fromhex("12 51 96 12 04 ad 12 4b 7e")),
        (0x4b87, bytes.fromhex("12 4c b0 12 03 2c")),
        (0xe4fb, bytes.fromhex("90 c6 56 e0 54 df f0 a3 e0 54 fb f0")),
    ]
    if initialize:
        checks.append((ENABLE_GATE_OFFSET, ORIGINAL_ENABLE_GATE))
    for offset, expected in checks:
        if body[offset:offset + len(expected)] != expected:
            raise ValueError(f"Source instructions differ at body/CPU 0x{offset:04X}.")
    if len(PATCHED_GPIO) != len(ORIGINAL_GPIO):
        raise ValueError("The GPIO patch must retain the original function length.")
    if initialize and len(PATCHED_INITIALIZATION_BRANCH) != len(ORIGINAL_INITIALIZATION_BRANCH):
        raise ValueError("The initialization branch must retain its original instruction length.")

    # ANL A,#DF -> ORL A,#20 at 51A3. This preloads the HDDPC latch ON.
    # All original output-control and mode writes retain their order and masks.
    # No code is inserted, relocated, or redirected; runtime off paths remain.
    body[GPIO_OFFSET:GPIO_OFFSET + len(ORIGINAL_GPIO)] = PATCHED_GPIO
    version = INIT_PATCH_VERSION if initialize else EXPECTED_VERSION
    body[VERSION_OFFSET] = version[0]
    allowed = {POWER_OFFSET, POWER_OFFSET + 1, VERSION_OFFSET}
    if initialize:
        # JNZ +08 -> JNZ +00: both outcomes now reach the existing mode-4
        # check at 2049. Keep the request/phase gates, timer path and callees.
        start = INITIALIZATION_BRANCH_OFFSET
        body[start:start + len(ORIGINAL_INITIALIZATION_BRANCH)] = PATCHED_INITIALIZATION_BRANCH
        allowed.add(start + 1)
    changed = {offset for offset, pair in enumerate(zip(image[4:-6], body))
               if pair[0] != pair[1]}
    if len(body) != BODY_SIZE or changed != allowed:
        count = "four" if initialize else "three"
        raise ValueError(f"The patch must change exactly the {count} reviewed body bytes.")
    return wrap_body(bytes(body))


def main() -> None:
    root = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--source", type=Path,
        default=root / "outputs/pdx-firmware-research-2026-12-08/firmware/AS_USB4_240129_00_00_00  PDX.bin",
    )
    parser.add_argument("--initialize", action="store_true",
                        help="Also test the original mode-4 timer initialization path despite the 0B2D override")
    parser.add_argument("--out-dir", type=Path)
    args = parser.parse_args()
    original = args.source.read_bytes()
    patched = build_patch(original, initialize=args.initialize)
    version = INIT_PATCH_VERSION if args.initialize else EXPECTED_VERSION
    if args.out_dir is None:
        args.out_dir = Path(__file__).with_name("build-hddpc-init" if args.initialize else "build-hddpc-startup")
    args.out_dir.mkdir(parents=True, exist_ok=True)
    output = args.out_dir / ("adt-pdx-hddpc-init.bin" if args.initialize else "adt-pdx-hddpc-startup.bin")
    output.write_bytes(patched)
    manifest = {
        "purpose": ("Original ADT PDX firmware with startup HDDPC ON and the existing mode-4 timer initialization path selected"
                    if args.initialize else "Original ADT PDX firmware with startup HDDPC requested ON"),
        "initialization_experiment": args.initialize,
        "source": str(args.source.resolve()),
        "source_sha256": SOURCE_SHA256,
        "output": str(output.resolve()),
        "output_sha256": hashlib.sha256(patched).hexdigest(),
        "size_bytes": len(patched),
        "body_bytes": BODY_SIZE,
        "hardware_tested": False,
        "raw_flash_address": "0x100",
        "expected_runtime_version": version.hex(" ").upper(),
        "version_is_a_diagnostic_marker_not_a_vendor_release": True,
        "body_offsets_changed": [f"0x{offset:04X}" for offset, pair in enumerate(
            zip(original[4:-6], patched[4:-6])) if pair[0] != pair[1]],
        "patches": [
            {
                "body_cpu_address": "0x51A3", "wrapped_file_offset": "0x51A7",
                "raw_flash_address_at_base_0x100": "0x52A7", "length": 2,
                "original_hex": "54 DF", "patched_hex": "44 20",
                "original_instruction": "ANL A,#0xDF", "patched_instruction": "ORL A,#0x20",
                "effect": "Set C656 bit 5 instead of clearing it in the GPIO initializer.",
            },
            {
                "body_cpu_address": "0x4CB4", "wrapped_file_offset": "0x4CB8",
                "raw_flash_address_at_base_0x100": "0x4DB8", "length": 1,
                "original_hex": "24", "patched_hex": f"{version[0]:02X}",
                "effect": f"Set the first reported version byte to the diagnostic marker {version[0]:02X}.",
            },
        ],
        "provenance": {
            "gpio_function_cpu_range": "0x5196..0x51CF",
            "original_gpio_hex": ORIGINAL_GPIO.hex(" ").upper(),
            "patched_gpio_hex": PATCHED_GPIO.hex(" ").upper(),
            "power_probe_image_sha256": "c4bef29a1abf8426b433a0867b34d535d2034e55990f6bc8fb568285c089ee5e",
            "reported_board_result": "The standalone HDDPC exercise lit the GLOTRENDS adapter LED.",
        },
        "limits": [
            "This is a startup experiment, not a complete PCIe/NVMe fix.",
            "The latch is set before the original C65B output-control and C62D mode writes; timing differs from the standalone probe.",
            "Normal shutdown, recovery, and boot-status paths can still clear HDDPC later.",
            "Existing branches can behave differently because they now observe HDDPC already set, including the E02E software-flag branch.",
            "No readiness flag, configuration table, USB handler, interrupt vector, or bank layout is patched.",
            "Reported version bytes identify this diagnostic build but do not prove the full image hash.",
        ],
    }
    if args.initialize:
        manifest["patches"].append({
            "body_cpu_address": "0x2048", "wrapped_file_offset": "0x204C",
            "raw_flash_address_at_base_0x100": "0x214C", "length": 1,
            "original_hex": "08", "patched_hex": "00",
            "original_instruction_at_0x2047": "JNZ 0x2051",
            "patched_instruction_at_0x2047": "JNZ 0x2049 (next instruction)",
            "effect": "Ignore only the 0B2D override branch; retain the 0A2A==4 check and original phase-1 timer path.",
        })
        manifest["limits"].extend([
            "E795=39 selects runtime mode 0A29=85 intentionally; this experiment overrides a skipped policy path, not a proven vendor bug.",
            "The existing E725 path also enables its second GPIO output, and normal recovery can cycle power OFF and ON.",
            "Enumeration can remain blocked by 0B62 even after the initialization path executes; no readiness condition is forced.",
            "Progress requires a board test; inherited RAM value 55 is not proof of 85 recovery calls.",
        ])
    (args.out_dir / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"Built {output}: {len(patched):,} bytes; original body and bank layout retained.")
    print(f"Changed {len(manifest['body_offsets_changed'])} body bytes; no code relocation.")
    print(f"SHA-256: {manifest['output_sha256']}")
    marker = version[:3].hex().upper() + "_" + "_".join(f"{value:02X}" for value in version[3:])
    print(f"Expected reported version: {marker} (diagnostic marker).")
    print("Offline build complete. Flashing and USB/PCIe validation require a board test.")


if __name__ == "__main__":
    main()
