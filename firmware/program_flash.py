#!/usr/bin/env python3
# /// script
# requires-python = ">=3.12"
# dependencies = ["spi-adapter==0.0.6"]
# ///
"""Preview or program explicit raw flash bytes through the Pico SPI adapter."""

from __future__ import annotations

import argparse
import hashlib
from pathlib import Path
import sys
import time

try:
    from .backup_flash import FLASH_SIZE, MAX_READ_CHUNK, check_endpoint, read_status, save_manifest, utc_now
    from .read_jedec_id import spi_speed
except ImportError:
    from backup_flash import FLASH_SIZE, MAX_READ_CHUNK, check_endpoint, read_status, save_manifest, utc_now
    from read_jedec_id import spi_speed


SECTOR_SIZE = 4096
PAGE_SIZE = 256
BP_MASK = 0x1C


class VerificationError(RuntimeError):
    """Readback differs from the intended bytes."""


def address_value(value: str) -> int:
    try:
        address = int(value, 0)
    except ValueError:
        raise argparse.ArgumentTypeError("Use an address in decimal or hexadecimal (0x...).") from None
    if address < 0:
        raise argparse.ArgumentTypeError("Use a nonnegative address.")
    return address


def save_bytes(path: Path, data: bytes) -> None:
    import os

    with path.open("xb") as output:
        output.write(data)
        output.flush()
        os.fsync(output.fileno())


def require_equal(actual: bytes, expected: bytes, address: int) -> None:
    if actual != expected:
        for offset, (got, wanted) in enumerate(zip(actual, expected)):
            if got != wanted:
                raise VerificationError(
                    f"Readback at 0x{address + offset:06X}: expected {wanted:02X}, got {got:02X}."
                )
        raise VerificationError(f"Readback length at 0x{address:06X}: expected {len(expected)}, got {len(actual)}.")


class FlashDevice:
    def __init__(self, adapter, *, cs: int = 0, speed: int = 100_000):
        self.adapter, self.cs, self.speed = adapter, cs, speed

    def snapshot(self) -> dict:
        result = {}
        check_endpoint(self.adapter, result, cs=self.cs, speed=self.speed)
        return result

    def status(self, opcode: int = 0x05) -> int:
        return read_status(self.adapter, opcode, cs=self.cs, speed=self.speed)

    def read(self, address: int, length: int) -> bytes:
        if address < 0 or length < 0 or address + length > FLASH_SIZE:
            raise ValueError("Read range exceeds the flash capacity.")
        result = bytearray()
        for offset in range(0, length, MAX_READ_CHUNK):
            count = min(MAX_READ_CHUNK, length - offset)
            command = b"\x03" + (address + offset).to_bytes(3, "big")
            response = self.adapter.send(
                command, extra_bytes=count, cs=self.cs, mode=0, speed=self.speed, read=True
            )
            if response is None or len(response) != 4 + count:
                raise RuntimeError(f"Incomplete read at 0x{address + offset:06X}; expected {4 + count} response bytes.")
            result.extend(response[4:])
        return bytes(result)

    def command(self, packet: bytes) -> None:
        response = self.adapter.send(
            packet, extra_bytes=0, cs=self.cs, mode=0, speed=self.speed, read=False
        )
        if response is None or bytes(response) != b"":
            raise RuntimeError(f"Adapter did not acknowledge command {packet[0]:02X}. Its outcome is uncertain.")

    def wait_ready(self, timeout: float = 2.0) -> int:
        deadline = time.monotonic() + timeout
        while True:
            sr1 = self.status()
            if not sr1 & 0x01:
                if self.status(0x35) & 0x80:
                    raise RuntimeError("Flash operation is suspended. No resume command was sent.")
                return sr1
            if time.monotonic() >= deadline:
                raise RuntimeError("Timed out while the flash remained BUSY.")
            time.sleep(0.005)

    def write_disable(self) -> None:
        self.wait_ready()
        self.command(b"\x04")
        if self.status() & 0x03:
            raise RuntimeError("Could not establish BUSY=0 and WEL=0 after Write Disable.")

    def write_enable(self) -> None:
        self.wait_ready()
        self.command(b"\x06")
        sr1 = self.status()
        if (sr1 & 0x03) != 0x02:
            raise RuntimeError("Write Enable failed: expected BUSY=0 and WEL=1.")

    def mutate(self, packet: bytes) -> None:
        self.write_enable()
        self.command(packet)
        if self.wait_ready() & 0x02:
            raise RuntimeError("WEL remained set. The erase/program command may have been rejected.")

    def erase_sector(self, address: int) -> None:
        if address < 0 or address % SECTOR_SIZE or address + SECTOR_SIZE > FLASH_SIZE:
            raise ValueError("Sector erase requires an aligned address inside the flash.")
        self.mutate(b"\x20" + address.to_bytes(3, "big"))

    def program_page(self, address: int, data: bytes) -> None:
        if not 1 <= len(data) <= MAX_READ_CHUNK or address < 0 or address + len(data) > FLASH_SIZE:
            raise ValueError("Program chunks must contain 1-252 bytes inside the flash.")
        if address // PAGE_SIZE != (address + len(data) - 1) // PAGE_SIZE:
            raise ValueError("Program chunks cannot cross a 256-byte page boundary.")
        self.mutate(b"\x02" + address.to_bytes(3, "big") + data)

    def program_erased(self, address: int, data: bytes) -> None:
        offset = 0
        while offset < len(data):
            count = min(MAX_READ_CHUNK, PAGE_SIZE - (address + offset) % PAGE_SIZE, len(data) - offset)
            chunk = data[offset:offset + count]
            if chunk != b"\xff" * count:
                self.program_page(address + offset, chunk)
            offset += count

    def set_volatile_sr1(self, target: int, original_statuses: dict) -> None:
        sr1 = self.wait_ready()
        if sr1 & 0x02:
            self.write_disable()
        # 50 does not clear a preexisting WEL. Keep 50 and 01 consecutive.
        self.command(b"\x50")
        # Exactly one data byte: a second byte would also address SR2.
        self.command(bytes([0x01, target & 0xFC]))
        time.sleep(0.001)  # Exceeds the 50 ns volatile-register refresh interval.
        after = self.snapshot()["statuses"]
        if after["SR1"] != (target & 0xFC) or any(
            after[name] != original_statuses[name] for name in ("SR2", "SR3")
        ):
            raise RuntimeError("Volatile SR1 verification failed, or SR2/SR3 changed.")


def require_standard_protection(statuses: dict) -> None:
    if statuses["SR3"] & 0x04:
        raise RuntimeError("WPS=1 selects individual locks. This tool does not change those locks.")
    if statuses["SR2"] & 0x40:
        raise RuntimeError("CMP=1 selects complementary protection. This tool does not change CMP.")


def require_status_settings(current: dict, saved: dict, expected_sr1: int) -> None:
    if (current["SR1"] & 0xFC) != (expected_sr1 & 0xFC) or any(
        current[name] != saved[name] for name in ("SR2", "SR3")
    ):
        raise RuntimeError("Flash status settings changed unexpectedly.")


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        description=__doc__,
        epilog="The address and file format must match your board. No ADT/PDX address is inferred.",
    )
    parser.add_argument("--port", required=True)
    parser.add_argument("--image", required=True, type=Path, help="File bytes to place at the explicit raw flash address")
    parser.add_argument("--address", required=True, type=address_value, help="Destination byte address; decimal or 0x...")
    parser.add_argument("--out-dir", required=True, type=Path, help="New session directory for backups, plan, and verification")
    parser.add_argument("--cs", type=int, choices=range(4), default=0)
    parser.add_argument("--speed", type=spi_speed, default=100_000)
    parser.add_argument("--write", action="store_true", help="Erase/program after the verified sector backups; default: read-only preview")
    parser.add_argument("--unprotect", action="store_true", help="Temporarily clear SR1 block-protect bits with a volatile write, then restore them")
    args = parser.parse_args(argv)
    if sys.version_info < (3, 12):
        print("Use Python 3.12 or newer, or run this script with uv run.", file=sys.stderr)
        return 2
    try:
        image = args.image.read_bytes()
        if not image or args.address + len(image) > FLASH_SIZE:
            raise RuntimeError("The image must be nonempty and fit at the requested address inside the 4 MiB flash.")
        args.out_dir.mkdir(parents=True, exist_ok=False)
    except (OSError, RuntimeError) as error:
        print(f"Invalid input or session directory: {error}", file=sys.stderr)
        return 2

    start = args.address // SECTOR_SIZE * SECTOR_SIZE
    end = (args.address + len(image) + SECTOR_SIZE - 1) // SECTOR_SIZE * SECTOR_SIZE
    manifest = {
        "created_utc": utc_now(), "state": "initializing", "write_requested": args.write,
        "verified": False, "backup_verified": False, "data_verified": False,
        "image": {"source": str(args.image.resolve()), "address": args.address,
                  "size_bytes": len(image), "sha256": hashlib.sha256(image).hexdigest()},
        "range": {"address": start, "length_bytes": end - start, "end_exclusive": end},
        "settings": {"port": args.port, "cs": args.cs, "mode": 0, "speed_hz": args.speed},
        "protection": {"unprotect_requested": args.unprotect, "temporary_unprotect_attempted": False,
                       "restoration_required": False, "restored": False},
        "checkpoints": {}, "sectors": [],
    }
    flash = None
    mutation_started = False
    stage = "saving image and manifest"
    code = 2
    try:
        save_bytes(args.out_dir / "image.bin", image)
        save_manifest(args.out_dir, manifest)
        print(f"{'WRITE' if args.write else 'READ-ONLY PREVIEW'}: {len(image):,} bytes at 0x{args.address:06X}.", flush=True)
        print(f"Affected sector span: 0x{start:06X}-0x{end - 1:06X} ({end - start:,} bytes).", flush=True)
        print(f"Image SHA-256: {manifest['image']['sha256']}", flush=True)
        print("Use normal board power, common GND, and an isolated or released bridge SPI bus with bridge reset held.", flush=True)
        stage = "opening adapter"
        from spi_adapter import SpiAdapter

        flash = FlashDevice(SpiAdapter(port=args.port), cs=args.cs, speed=args.speed)
        for number in (1, 2):
            stage = f"checking flash before sector backup {number}"
            checkpoint = flash.snapshot()
            manifest["checkpoints"][f"before-{number}"] = checkpoint
            stage = f"reading affected sectors, pass {number}/2"
            print(stage, flush=True)
            data = flash.read(start, end - start)
            save_bytes(args.out_dir / f"before-{number}.bin", data)
            manifest[f"backup_{number}_sha256"] = hashlib.sha256(data).hexdigest()
            if number == 1:
                original, original_statuses = data, checkpoint["statuses"]
                manifest["protection"]["original_statuses"] = original_statuses
            else:
                require_equal(data, original, start)
                if checkpoint["statuses"] != original_statuses:
                    raise RuntimeError("Flash status changed between the backup reads.")
        stage = "checking flash after sector backups"
        manifest["checkpoints"]["after-backups"] = flash.snapshot()
        if manifest["checkpoints"]["after-backups"]["statuses"] != original_statuses:
            raise RuntimeError("Flash status changed during the backup reads.")
        manifest["backup_verified"] = True
        desired = bytearray(original)
        desired[args.address - start:args.address - start + len(image)] = image
        desired = bytes(desired)
        save_bytes(args.out_dir / "desired.bin", desired)
        for address in range(start, end, SECTOR_SIZE):
            offset = address - start
            changed = original[offset:offset + SECTOR_SIZE] != desired[offset:offset + SECTOR_SIZE]
            manifest["sectors"].append({"address": address, "changed": changed, "erased": False, "verified": False})
        changed_count = sum(record["changed"] for record in manifest["sectors"])
        print(f"Plan: {changed_count} changed sector(s); bytes outside the image retain their saved values.", flush=True)
        print("Status: " + ", ".join(f"{name}={value:02X}" for name, value in original_statuses.items()), flush=True)
        save_manifest(args.out_dir, manifest)
        if not args.write:
            manifest["state"] = "preview"
            print("PREVIEW complete. No write-enable, erase, program, or status-write commands were sent.", flush=True)
            if original_statuses["SR1"] & BP_MASK:
                print("Block protection is set. Programming also requires --unprotect for the supported protection mode.", flush=True)
            code = 0
        else:
            stage = "checking write protection"
            expected_sr1 = original_statuses["SR1"]
            if changed_count:
                require_standard_protection(original_statuses)
                if original_statuses["SR1"] & BP_MASK:
                    if not args.unprotect:
                        raise RuntimeError("Block protection is set. Use --unprotect to request a temporary volatile BP change.")
                    if original_statuses["SR1"] & 0x80 or original_statuses["SR2"] & 0x01:
                        raise RuntimeError("Status-register protection is set. This tool does not unlock SRP/SRL.")
                    stage = "temporarily clearing block protection"
                    manifest["protection"].update(temporary_unprotect_attempted=True, restoration_required=True)
                    save_manifest(args.out_dir, manifest)
                    mutation_started = True
                    expected_sr1 &= ~BP_MASK
                    flash.set_volatile_sr1(expected_sr1, original_statuses)
                for record in manifest["sectors"]:
                    if not record["changed"]:
                        continue
                    address = record["address"]
                    stage = f"checking flash before sector 0x{address:06X}"
                    current = flash.snapshot()["statuses"]
                    require_standard_protection(current)
                    require_status_settings(current, original_statuses, expected_sr1)
                    if current["SR1"] & BP_MASK:
                        raise RuntimeError("Block protection changed before a sector write.")
                    offset = address - start
                    sector = desired[offset:offset + SECTOR_SIZE]
                    stage = f"erasing sector 0x{address:06X}"
                    manifest["state"] = "writing"
                    record["erase_attempted"] = True
                    save_manifest(args.out_dir, manifest)
                    print(stage, flush=True)
                    mutation_started = True
                    flash.erase_sector(address)
                    require_equal(flash.read(address, SECTOR_SIZE), b"\xff" * SECTOR_SIZE, address)
                    record["erased"] = True
                    stage = f"programming sector 0x{address:06X}"
                    flash.program_erased(address, sector)
                    stage = f"verifying sector 0x{address:06X}"
                    actual = flash.read(address, SECTOR_SIZE)
                    if actual != sector:
                        save_bytes(args.out_dir / f"failed-sector-{address:06X}.bin", actual)
                    require_equal(actual, sector, address)
                    record["verified"] = True
                    save_manifest(args.out_dir, manifest)
            stage = "verifying the complete affected span"
            readback = flash.read(start, end - start)
            save_bytes(args.out_dir / "readback.bin", readback)
            require_equal(readback, desired, start)
            manifest["readback_sha256"] = hashlib.sha256(readback).hexdigest()
            manifest["data_verified"] = True
            manifest["checkpoints"]["after-data"] = flash.snapshot()
            require_status_settings(manifest["checkpoints"]["after-data"]["statuses"], original_statuses, expected_sr1)
            manifest["state"] = "data-verified"
            code = 0
    except KeyboardInterrupt:
        manifest["state"] = "interrupted"
        manifest["error"] = {"stage": stage, "type": "KeyboardInterrupt", "message": "Interrupted by user"}
        print(f"Interrupted during {stage}. Saved sector backups remain available.", file=sys.stderr)
        code = 130
    except (OSError, RuntimeError, AssertionError, ImportError, SyntaxError) as error:
        manifest["state"] = "mismatch" if isinstance(error, VerificationError) else "error"
        manifest["error"] = {"stage": stage, "type": type(error).__name__, "message": str(error)}
        print(f"ERROR during {stage}: {error or type(error).__name__}", file=sys.stderr)
        code = 1 if isinstance(error, VerificationError) else 2
    finally:
        manifest["mutation_started"] = mutation_started
        if mutation_started and flash is not None:
            try:
                flash.write_disable()
                protection = manifest["protection"]
                saved = protection["original_statuses"]
                if protection["restoration_required"]:
                    flash.set_volatile_sr1(saved["SR1"], saved)
                    protection["restored"] = True
                final = flash.snapshot()
                protection["final_statuses"] = final["statuses"]
                require_status_settings(final["statuses"], saved, saved["SR1"])
            except (OSError, RuntimeError, AssertionError, KeyboardInterrupt) as error:
                manifest["protection"]["restored"] = False
                manifest["cleanup_error"] = str(error) or type(error).__name__
                print(f"Cleanup incomplete: {error or type(error).__name__}. Protection restoration is unverified.", file=sys.stderr)
                if code == 0:
                    manifest["state"] = "error"
                    code = 2
        if code == 0 and args.write and manifest["data_verified"]:
            manifest["state"] = "verified"
            manifest["verified"] = True
        try:
            save_manifest(args.out_dir, manifest)
        except OSError as error:
            print(f"Could not save final session manifest: {error}", file=sys.stderr)
            code = 2
    if code == 0 and args.write:
        print("PASS: File bytes and preserved sector bytes match the flash readback.", flush=True)
        print("This verifies stored bytes. Board boot and firmware compatibility require a separate check.", flush=True)
    print(f"Session directory: {args.out_dir}", flush=True)
    return code


if __name__ == "__main__":
    sys.exit(main())
