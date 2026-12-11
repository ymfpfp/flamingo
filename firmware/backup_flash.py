#!/usr/bin/env python3
# /// script
# requires-python = ">=3.12"
# dependencies = ["spi-adapter==0.0.6"]
# ///
"""Read and compare two W25Q32JV dumps without changing flash. Default: full chip."""

from __future__ import annotations

import argparse
from datetime import datetime, timezone
import hashlib
import json
import math
import os
from pathlib import Path
import sys

try:
    from .read_jedec_id import EXPECTED_ID, read_id, spi_speed
except ImportError:
    from read_jedec_id import EXPECTED_ID, read_id, spi_speed


FLASH_SIZE = 4 * 1024 * 1024
MAX_READ_CHUNK = 252  # Four address/opcode bytes plus data fit the 256-byte API limit.
PROGRESS_BYTES = 128 * 1024


class BackupRefused(RuntimeError):
    """The flash state or identity does not permit this backup."""


def byte_count(value: str) -> int:
    try:
        count = int(value, 0)
    except ValueError:
        raise argparse.ArgumentTypeError("Use a byte count in decimal or hexadecimal (0x...).") from None
    if count < 1:
        raise argparse.ArgumentTypeError("Use a positive byte count.")
    return count


def utc_now() -> str:
    return datetime.now(timezone.utc).isoformat()


def read_status(adapter, opcode: int, *, cs: int, speed: int) -> int:
    response = adapter.send(
        bytes([opcode]), extra_bytes=1, cs=cs, mode=0, speed=speed, read=True
    )
    if response is None or len(response) != 2:
        length = "no response" if response is None else f"{len(response)} bytes"
        raise RuntimeError(f"Status command {opcode:02X}: expected two response bytes; got {length}.")
    return response[1]  # The byte received during the opcode is undefined.


def check_endpoint(adapter, endpoint: dict, *, cs: int, speed: int) -> None:
    endpoint["time_utc"] = utc_now()
    statuses = endpoint["statuses"] = {}
    for name, opcode in (("SR1", 0x05), ("SR2", 0x35), ("SR3", 0x15)):
        statuses[name] = read_status(adapter, opcode, cs=cs, speed=speed)
    if statuses["SR1"] & 0x01:
        raise BackupRefused("Flash is BUSY (SR1 bit 0). No reset or resume command was sent.")
    if statuses["SR2"] & 0x80:
        raise BackupRefused("Flash operation is suspended (SR2 bit 7). No resume command was sent.")
    identity = read_id(adapter, cs=cs, speed=speed)
    endpoint["jedec_id"] = identity.hex(" ").upper()
    if identity != EXPECTED_ID:
        raise BackupRefused(f"Unexpected JEDEC ID {endpoint['jedec_id']}; expected EF 40 16.")
    endpoint["valid"] = True


def summarize_file(path: Path) -> dict:
    data = path.read_bytes()
    classification = (
        "empty" if not data else "all-FF" if data == b"\xff" * len(data)
        else "all-00" if data == b"\x00" * len(data) else "mixed"
    )
    return {
        "file": path.name,
        "byte_count": len(data),
        "sha256": hashlib.sha256(data).hexdigest(),
        "classification": classification,
    }


def save_manifest(directory: Path, manifest: dict) -> None:
    # The output directory belongs to this run. Create the first manifest exclusively;
    # replace only that run's manifest on later checkpoints.
    manifest["updated_utc"] = utc_now()
    temporary = directory / "manifest.json.partial"
    created_temporary = False
    try:
        with temporary.open("x", encoding="utf-8") as output:
            created_temporary = True
            json.dump(manifest, output, indent=2)
            output.write("\n")
            output.flush()
            os.fsync(output.fileno())
        os.replace(temporary, directory / "manifest.json")
    finally:
        if created_temporary:
            temporary.unlink(missing_ok=True)


def read_pass(adapter, directory: Path, record: dict, *, cs: int, speed: int, length: int) -> None:
    partial = directory / record["partial_file"]
    destination = directory / record["final_file"]
    with partial.open("xb") as output:
        next_progress = PROGRESS_BYTES
        for address in range(0, length, MAX_READ_CHUNK):
            count = min(MAX_READ_CHUNK, length - address)
            command = b"\x03" + address.to_bytes(3, "big")
            response = adapter.send(
                command, extra_bytes=count, cs=cs, mode=0, speed=speed, read=True
            )
            if response is None or len(response) != 4 + count:
                response_length = "no response" if response is None else f"{len(response)} bytes"
                raise RuntimeError(
                    f"Read at 0x{address:06X}: expected {4 + count} response bytes; got {response_length}."
                )
            output.write(bytes(response[4:]))
            record["byte_count"] = address + count
            if record["byte_count"] >= next_progress or record["byte_count"] == length:
                print(f"{record['final_file']}: {record['byte_count']:,}/{length:,} bytes", flush=True)
                next_progress += PROGRESS_BYTES
        output.flush()
        os.fsync(output.fileno())
    # Link only after the file is closed. Unlike rename, this refuses an existing name.
    os.link(partial, destination)
    partial.unlink()
    record.update(summarize_file(destination))
    record["complete"] = True


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", required=True, help="Pico SPI-adapter serial port")
    parser.add_argument("--out-dir", required=True, type=Path, help="New backup directory; must not already exist")
    parser.add_argument("--cs", type=int, choices=range(4), default=0)
    parser.add_argument("--speed", type=spi_speed, default=100_000)
    parser.add_argument(
        "--length", type=byte_count,
        help="Bytes to read from address 0 (decimal or 0x...); default: all 4 MiB. A shorter read is a partial inspection.",
    )
    args = parser.parse_args(argv)
    length = FLASH_SIZE if args.length is None else args.length
    if length > FLASH_SIZE:
        parser.error(f"--length cannot exceed the flash capacity of {FLASH_SIZE} bytes.")
    full_chip = length == FLASH_SIZE
    if sys.version_info < (3, 12):
        print("Use Python 3.12 or newer, or run this script with uv run.", file=sys.stderr)
        return 2
    try:
        args.out_dir.mkdir(parents=True, exist_ok=False)
    except OSError as error:
        print(f"Cannot create a new backup directory: {error}", file=sys.stderr)
        return 2

    manifest = {
        "created_utc": utc_now(),
        "state": "initializing",
        "verified": False,
        "requested_region_verified": False,
        "scope": "full-chip" if full_chip else "partial-region",
        "settings": {
            "port": args.port, "cs": args.cs, "mode": 0, "speed_hz": args.speed,
            "flash_size_bytes": FLASH_SIZE, "expected_jedec_id": "EF 40 16",
            "spi_adapter_version": "0.0.6", "max_read_chunk_bytes": MAX_READ_CHUNK,
            "start_address": 0, "read_length_bytes": length,
        },
        "passes": [],
    }
    code = 2
    stage = "saving initial manifest"
    try:
        save_manifest(args.out_dir, manifest)
        minimum_seconds = 2 * (length + 4 * math.ceil(length / MAX_READ_CHUNK)) * 8 / args.speed
        print(f"Two {length:,}-byte reads from address 0, CS{args.cs}, mode 0, {args.speed:,} Hz.", flush=True)
        if not full_chip:
            print(f"PARTIAL INSPECTION: {length:,} of {FLASH_SIZE:,} bytes. The rest of the chip remains unread.", flush=True)
        duration = (
            f"{minimum_seconds:.1f} seconds" if minimum_seconds < 60
            else f"{minimum_seconds / 60:.1f} minutes"
        )
        print(f"Minimum SPI wire time: {duration}; USB/serial overhead adds time.", flush=True)
        print("Use board power, common GND, and an isolated or released bridge SPI bus.", flush=True)
        stage = "opening adapter"
        from spi_adapter import SpiAdapter

        adapter = SpiAdapter(port=args.port)
        for number in (1, 2):
            record = {
                "pass": number, "final_file": f"read-{number}.bin",
                "partial_file": f"read-{number}.bin.partial", "byte_count": 0,
                "complete": False, "before": {}, "after": {},
            }
            manifest["passes"].append(record)
            stage = f"checking flash before pass {number}"
            check_endpoint(adapter, record["before"], cs=args.cs, speed=args.speed)
            manifest["state"] = "reading"
            save_manifest(args.out_dir, manifest)
            stage = f"reading pass {number}"
            read_pass(adapter, args.out_dir, record, cs=args.cs, speed=args.speed, length=length)
            stage = f"checking flash after pass {number}"
            check_endpoint(adapter, record["after"], cs=args.cs, speed=args.speed)
            save_manifest(args.out_dir, manifest)
        stage = "comparing complete backups"
        first, second = manifest["passes"]
        identical = (args.out_dir / first["final_file"]).read_bytes() == (args.out_dir / second["final_file"]).read_bytes()
        manifest["byte_for_byte_match"] = identical
        manifest["sha256_match"] = first["sha256"] == second["sha256"]
        endpoints_valid = all(
            record["complete"] and record["byte_count"] == length
            and record["before"].get("valid") and record["after"].get("valid")
            for record in manifest["passes"]
        )
        if not identical or not manifest["sha256_match"] or not endpoints_valid:
            manifest["state"] = "mismatch"
            print("FAIL: Backup reads differ. Both complete dumps are preserved.", file=sys.stderr)
            code = 1
        else:
            manifest["state"] = "verified" if full_chip else "partial-verified"
            manifest["verified"] = full_chip
            manifest["requested_region_verified"] = True
            code = 0
    except KeyboardInterrupt:
        manifest["state"] = "interrupted"
        manifest["error"] = {"stage": stage, "type": "KeyboardInterrupt", "message": "Interrupted by user"}
        print("Interrupted. Completed and partial data are preserved.", file=sys.stderr)
        code = 130
    except (ImportError, SyntaxError, OSError, RuntimeError, AssertionError) as error:
        manifest["state"] = "refused" if isinstance(error, BackupRefused) else "error"
        manifest["error"] = {"stage": stage, "type": type(error).__name__, "message": str(error)}
        print(f"ERROR during {stage}: {error}", file=sys.stderr)
        code = 2
    finally:
        try:
            for record in manifest["passes"]:
                final_path = args.out_dir / record["final_file"]
                path = final_path if final_path.is_file() else args.out_dir / record["partial_file"]
                if path.is_file():
                    record.update(summarize_file(path))
                    record["complete"] = path == final_path and record["byte_count"] == length
            save_manifest(args.out_dir, manifest)
        except (OSError, RuntimeError) as error:
            print(f"Could not save backup manifest: {error}", file=sys.stderr)
            code = 2
    if code == 0:
        label = "complete backups" if full_chip else "partial region reads"
        print(f"PASS: Two {label} match byte-for-byte and SHA-256: {manifest['passes'][0]['sha256']}")
        if not full_chip:
            print("Partial inspection passed. This is not a full-chip backup.")
        print(f"Data classification: {manifest['passes'][0]['classification']}. This does not validate firmware compatibility.")
    print(f"Backup directory: {args.out_dir}", flush=True)
    return code


if __name__ == "__main__":
    sys.exit(main())
