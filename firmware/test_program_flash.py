"""Exercise the uploader against an in-memory NOR flash. No hardware is opened."""

from contextlib import redirect_stderr, redirect_stdout
import hashlib
import io
import json
from pathlib import Path
import sys
import tempfile
from types import ModuleType, SimpleNamespace
import unittest
from unittest.mock import Mock, patch

import program_flash as uploader


class NorFlash:
    """A flash model that enforces the command and page-program rules."""

    def __init__(self, *, sr1=0, sr2=0x02, sr3=0x60, fault=None, size=4 * 4096):
        pattern = bytes((index * 17 + 29) % 251 for index in range(251))
        self.memory = bytearray((pattern * ((size + 250) // 251))[:size])
        self.original = bytes(self.memory)
        self.sr1 = sr1 & 0xFC
        self.nonvolatile_sr1 = self.sr1
        self.sr2 = sr2
        self.sr3 = sr3
        self.wel = bool(sr1 & 0x02)
        self.volatile_enable = False
        self.busy_reads = 0
        self.transactions = []
        self.erases = []
        self.programs = []
        self.status_writes = []
        self.read_counts = {}
        self.id_bytes = bytes.fromhex("EF 40 16")
        self.fault = fault
        self.ignore_wren = False
        self.stuck_busy = False

    @property
    def commands(self):
        return [entry["data"][0] for entry in self.transactions]

    def send(self, data, *, extra_bytes=0, cs=0, mode=0, speed=100_000, read=True):
        data = bytes(data)
        transaction = {
            "data": data, "extra_bytes": extra_bytes, "cs": cs,
            "mode": mode, "speed": speed, "read": read,
        }
        self.transactions.append(transaction)
        assert data and len(data) + extra_bytes <= 256, "Adapter transaction exceeds 256 bytes"
        assert mode == 0
        assert isinstance(read, bool)
        if self.fault is not None:
            result = self.fault(self, transaction)
            if result is not NotImplemented:
                return result

        opcode = data[0]
        if opcode == 0x9F:
            assert data == b"\x9f" and extra_bytes == 3 and read
            return b"\xa5" + self.id_bytes
        if opcode in (0x05, 0x35, 0x15):
            assert len(data) == 1 and extra_bytes == 1 and read
            if opcode == 0x05:
                busy = self.stuck_busy or self.busy_reads > 0
                value = self.sr1 | (2 if self.wel else 0) | (1 if busy else 0)
                self.busy_reads = max(0, self.busy_reads - 1)
            else:
                value = self.sr2 if opcode == 0x35 else self.sr3
            return bytes([0xAA, value])
        if opcode == 0x03:
            assert len(data) == 4 and extra_bytes > 0 and read
            address = int.from_bytes(data[1:], "big")
            assert 0 <= address < address + extra_bytes <= len(self.memory)
            self.read_counts[address] = self.read_counts.get(address, 0) + 1
            return b"\xaa\xbb\xcc\xdd" + bytes(self.memory[address:address + extra_bytes])

        assert extra_bytes == 0, "Mutation command contains unexpected dummy bytes"
        assert not self.stuck_busy and self.busy_reads == 0, "Mutation issued while flash is busy"
        if opcode == 0x06:
            assert data == b"\x06"
            self.wel = not self.ignore_wren
        elif opcode == 0x04:
            assert data == b"\x04"
            self.wel = False
        elif opcode == 0x50:
            assert data == b"\x50"
            self.volatile_enable = True
        elif opcode == 0x01:
            assert len(data) == 2, "Only a single SR1 byte may be changed"
            assert self.volatile_enable, "A nonvolatile status-register write is forbidden"
            assert not self.wel, "Volatile SR1 write must not use WREN"
            self.status_writes.append((self.sr1, data[1] & 0xFC))
            self.sr1 = data[1] & 0xFC
            self.volatile_enable = False
        elif opcode == 0x20:
            assert len(data) == 4 and self.wel, "Sector erase requires WREN"
            assert not self.sr1 & 0x1C and not self.sr2 & 0x40 and not self.sr3 & 0x04
            address = int.from_bytes(data[1:], "big")
            assert address % 4096 == 0 and address + 4096 <= len(self.memory)
            self.memory[address:address + 4096] = b"\xff" * 4096
            self.erases.append(address)
            self.wel = False
            self.busy_reads = 1
        elif opcode == 0x02:
            assert len(data) > 4 and self.wel, "Page program requires WREN"
            assert not self.sr1 & 0x1C and not self.sr2 & 0x40 and not self.sr3 & 0x04
            address = int.from_bytes(data[1:4], "big")
            payload = data[4:]
            assert 0 < len(payload) <= 252
            assert address // 256 == (address + len(payload) - 1) // 256, "Page boundary crossed"
            assert address + len(payload) <= len(self.memory)
            for index, value in enumerate(payload):
                self.memory[address + index] &= value
            self.programs.append((address, payload))
            self.wel = False
            self.busy_reads = 1
        else:
            raise AssertionError(f"Unexpected flash opcode {opcode:02X}")
        return bytes(len(data)) if read else b""


class ProgramFlashTests(unittest.TestCase):
    def run_upload(self, root, *, model=None, image=None, address=0x123, args=(), open_error=None):
        directory = Path(root) / "run"
        image_path = Path(root) / "firmware.bin"
        image = bytes((index * 31) % 256 for index in range(700)) if image is None else image
        image_path.write_bytes(image)
        model = NorFlash() if model is None else model
        constructor = Mock(return_value=model, side_effect=open_error)
        package = ModuleType("spi_adapter")
        package.SpiAdapter = constructor
        output, errors = io.StringIO(), io.StringIO()
        clock = Mock(side_effect=(index / 100 for index in range(100_000)))
        with (
            patch.dict(sys.modules, {"spi_adapter": package}),
            patch.object(uploader.time, "sleep"),
            patch.object(uploader.time, "monotonic", clock),
            redirect_stdout(output), redirect_stderr(errors),
        ):
            try:
                code = uploader.main([
                    "--port", "FAKE", "--image", str(image_path),
                    "--address", str(address), "--out-dir", str(directory), *args,
                ])
            except SystemExit as error:
                code = error.code
        manifest_path = directory / "manifest.json"
        manifest = json.loads(manifest_path.read_text()) if manifest_path.exists() else None
        return SimpleNamespace(
            code=code, model=model, constructor=constructor, image=image,
            image_path=image_path, directory=directory, manifest=manifest,
            out=output.getvalue(), err=errors.getvalue(),
        )

    def assert_no_array_writes(self, result):
        self.assertEqual(result.model.erases, [])
        self.assertEqual(result.model.programs, [])
        self.assertEqual(bytes(result.model.memory), result.model.original)

    def test_preview_is_read_only_and_saves_the_affected_sectors(self):
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, model=NorFlash(sr1=0x1C))
            self.assertEqual(result.code, 0, result.err)
            self.assert_no_array_writes(result)
            self.assertTrue(set(result.model.commands) <= {0x03, 0x05, 0x35, 0x15, 0x9F})
            saved = [path.read_bytes() for path in result.directory.glob("*.bin")]
            self.assertIn(result.model.original[:4096], saved)
            self.assertIn(result.image, saved)
            self.assertIsNotNone(result.manifest)
            self.assertEqual(result.manifest["state"], "preview")
            self.assertTrue(result.manifest["backup_verified"])
            self.assertFalse(result.manifest["data_verified"])
            self.assertFalse(result.manifest["write_requested"])
            self.assertEqual(result.manifest["range"], {"address": 0, "length_bytes": 4096, "end_exclusive": 4096})
            self.assertEqual((result.directory / "before-1.bin").read_bytes(), result.model.original[:4096])
            self.assertEqual((result.directory / "before-2.bin").read_bytes(), result.model.original[:4096])

    def test_write_preserves_sector_neighbors_and_untouched_sectors(self):
        image = bytes((index * 7) % 256 for index in range(900))
        address = 4090
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, image=image, address=address, args=["--write"])
            self.assertEqual(result.code, 0, result.err)
            expected = bytearray(result.model.original)
            expected[address:address + len(image)] = image
            self.assertEqual(result.model.memory, expected)
            self.assertEqual(set(result.model.erases), {0, 4096})
            self.assertTrue(result.model.programs)
            self.assertFalse(result.model.wel)
            self.assertEqual(result.manifest["state"], "verified")
            self.assertTrue(result.manifest["backup_verified"])
            self.assertTrue(result.manifest["data_verified"])
            self.assertTrue(result.manifest["write_requested"])
            self.assertEqual(result.manifest["range"], {"address": 0, "length_bytes": 8192, "end_exclusive": 8192})
            self.assertEqual(result.manifest["image"]["address"], address)
            self.assertEqual(result.manifest["image"]["size_bytes"], len(image))
            self.assertEqual(result.manifest["image"]["sha256"], hashlib.sha256(image).hexdigest())
            self.assertEqual((result.directory / "desired.bin").read_bytes(), bytes(expected[:8192]))
            self.assertEqual((result.directory / "readback.bin").read_bytes(), bytes(expected[:8192]))
            for transaction in result.model.transactions:
                self.assertLessEqual(len(transaction["data"]) + transaction["extra_bytes"], 256)

    def test_supplied_cs_speed_and_mode_reach_every_transaction(self):
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, args=["--write", "--cs", "2", "--speed", "25000"])
            self.assertEqual(result.code, 0, result.err)
            for transaction in result.model.transactions:
                self.assertEqual(transaction["cs"], 2)
                self.assertEqual(transaction["speed"], 25_000)
                self.assertEqual(transaction["mode"], 0)

    def test_backups_are_saved_and_verified_before_the_first_mutation(self):
        with tempfile.TemporaryDirectory() as root:
            directory = Path(root) / "run"
            checked = False

            def fault(model, transaction):
                nonlocal checked
                if transaction["data"][0] in (0x06, 0x50, 0x20, 0x02) and not checked:
                    checked = True
                    self.assertEqual((directory / "before-1.bin").read_bytes(), model.original[:4096])
                    self.assertEqual((directory / "before-2.bin").read_bytes(), model.original[:4096])
                    manifest = json.loads((directory / "manifest.json").read_text())
                    self.assertTrue(manifest["backup_verified"])
                    self.assertTrue((directory / "desired.bin").is_file())
                return NotImplemented

            result = self.run_upload(root, model=NorFlash(fault=fault), args=["--write"])
            self.assertEqual(result.code, 0, result.err)
            self.assertTrue(checked)

    def test_protected_write_is_refused_without_explicit_unprotect(self):
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, model=NorFlash(sr1=0x1C), args=["--write"])
            self.assertEqual(result.code, 2, result.err)
            self.assert_no_array_writes(result)
            self.assertEqual(result.model.status_writes, [])
            self.assertNotIn(0x06, result.model.commands)

    def test_volatile_unprotect_restores_original_protection_and_preserves_other_registers(self):
        model = NorFlash(sr1=0x3C)
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, model=model, args=["--write", "--unprotect"])
            self.assertEqual(result.code, 0, result.err)
            self.assertEqual(model.status_writes, [(0x3C, 0x20), (0x20, 0x3C)])
            self.assertEqual(model.sr1, 0x3C)
            self.assertEqual(model.nonvolatile_sr1, 0x3C)
            self.assertEqual(model.sr2, 0x02)
            self.assertEqual(model.sr3, 0x60)
            self.assertFalse(model.wel)
            self.assertTrue(result.manifest["protection"]["temporary_unprotect_attempted"])
            self.assertTrue(result.manifest["protection"]["restored"])
            expected = bytearray(model.original)
            expected[0x123:0x123 + len(result.image)] = result.image
            self.assertEqual(model.memory, expected)

    def test_unsupported_protection_modes_are_refused_without_mutations(self):
        for settings in ({"sr1": 0x1C, "sr2": 0x42}, {"sr1": 0x1C, "sr3": 0x64}):
            with self.subTest(settings=settings), tempfile.TemporaryDirectory() as root:
                result = self.run_upload(root, model=NorFlash(**settings), args=["--write", "--unprotect"])
                self.assertEqual(result.code, 2, result.err)
                self.assert_no_array_writes(result)
                self.assertEqual(result.model.status_writes, [])

    def test_erased_protected_flash_gets_the_exact_image_without_nv_status_changes(self):
        model = NorFlash(sr1=0x1C)
        model.memory[:] = b"\xff" * len(model.memory)
        model.original = bytes(model.memory)
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, model=model, args=["--write", "--unprotect"])
            self.assertEqual(result.code, 0, result.err)
            self.assertEqual(model.memory[0x123:0x123 + len(result.image)], result.image)
            self.assertEqual(model.memory[:0x123], b"\xff" * 0x123)
            self.assertEqual(model.memory[0x123 + len(result.image):], b"\xff" * (len(model.memory) - 0x123 - len(result.image)))
            self.assertEqual(model.sr1, 0x1C)
            self.assertEqual(model.nonvolatile_sr1, 0x1C)
            self.assertEqual(model.sr2, 0x02)
            self.assertEqual(model.sr3, 0x60)

    def test_existing_wel_is_cleared_before_the_volatile_status_write(self):
        model = NorFlash(sr1=0x1E)
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, model=model, args=["--write", "--unprotect"])
            self.assertEqual(result.code, 0, result.err)
            self.assertLess(model.commands.index(0x04), model.commands.index(0x50))
            self.assertEqual(model.status_writes, [(0x1C, 0), (0, 0x1C)])
            self.assertEqual(model.nonvolatile_sr1, 0x1C)
            self.assertEqual(model.sr1, 0x1C)
            self.assertFalse(model.wel)
            self.assertTrue(result.manifest["protection"]["restored"])

    def test_matching_image_needs_no_unprotect_erase_or_program(self):
        model = NorFlash(sr1=0x1C)
        address = 0x123
        image = model.original[address:address + 700]
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, model=model, image=image, address=address, args=["--write"])
            self.assertEqual(result.code, 0, result.err)
            self.assert_no_array_writes(result)
            self.assertTrue(set(model.commands) <= {0x03, 0x05, 0x35, 0x15, 0x9F})
            self.assertTrue(result.manifest["verified"])
            self.assertTrue(result.manifest["data_verified"])
            self.assertFalse(result.manifest["protection"]["restoration_required"])
            self.assertFalse(result.manifest["protection"]["temporary_unprotect_attempted"])
            self.assertTrue(all(not record["changed"] for record in result.manifest["sectors"]))

    def test_failed_write_enable_stops_before_erase(self):
        model = NorFlash()
        model.ignore_wren = True
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, model=model, args=["--write"])
            self.assertEqual(result.code, 2, result.err)
            self.assert_no_array_writes(result)
            self.assertIn(0x06, model.commands)

    def test_differing_backup_reads_stop_before_any_write(self):
        def fault(model, transaction):
            if transaction["data"][0] == 0x03:
                address = int.from_bytes(transaction["data"][1:], "big")
                if model.read_counts.get(address, 0) >= 1:
                    original = model.memory[address:address + transaction["extra_bytes"]]
                    return b"\x00" * 4 + bytes([original[0] ^ 1]) + bytes(original[1:])
            return NotImplemented

        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, model=NorFlash(fault=fault), args=["--write"])
            self.assertEqual(result.code, 1, result.err)
            self.assert_no_array_writes(result)
            self.assertNotIn(0x06, result.model.commands)

    def test_verification_mismatch_fails_and_restores_protection(self):
        def fault(model, transaction):
            if transaction["data"][0] == 0x03 and model.programs:
                address = int.from_bytes(transaction["data"][1:], "big")
                contents = model.memory[address:address + transaction["extra_bytes"]]
                return b"\x00" * 4 + bytes([contents[0] ^ 1]) + bytes(contents[1:])
            return NotImplemented

        with tempfile.TemporaryDirectory() as root:
            model = NorFlash(sr1=0x1C, fault=fault)
            result = self.run_upload(root, model=model, args=["--write", "--unprotect"])
            self.assertEqual(result.code, 1, result.err)
            self.assertEqual(model.sr1, 0x1C)
            self.assertIn((0, 0x1C), model.status_writes)
            self.assertEqual(result.manifest["state"], "mismatch")
            self.assertFalse(result.manifest["data_verified"])
            self.assertNotIn("PASS:", result.out)

    def test_transport_error_after_erase_preserves_backup_and_restores_protection(self):
        def fault(model, transaction):
            if transaction["data"][0] == 0x02:
                raise OSError("serial link lost before page program")
            return NotImplemented

        with tempfile.TemporaryDirectory() as root:
            model = NorFlash(sr1=0x1C, fault=fault)
            result = self.run_upload(root, model=model, args=["--write", "--unprotect"])
            self.assertEqual(result.code, 2, result.err)
            self.assertTrue(model.erases)
            self.assertEqual(model.sr1, 0x1C)
            saved = [path.read_bytes() for path in result.directory.glob("*.bin")]
            self.assertIn(model.original[:4096], saved)
            self.assertIsNotNone(result.manifest)
            self.assertEqual(result.manifest["state"], "error")
            self.assertFalse(result.manifest["data_verified"])
            self.assertNotIn("PASS:", result.out)

    def test_lost_erase_ack_records_the_uncertain_attempt_and_keeps_the_backup(self):
        def fault(model, transaction):
            data = transaction["data"]
            if data[0] == 0x20:
                address = int.from_bytes(data[1:], "big")
                model.memory[address:address + 4096] = b"\xff" * 4096
                model.erases.append(address)
                model.wel = False
                model.busy_reads = 1
                return None
            return NotImplemented

        with tempfile.TemporaryDirectory() as root:
            model = NorFlash(sr1=0x1C, fault=fault)
            result = self.run_upload(root, model=model, args=["--write", "--unprotect"])
            self.assertEqual(result.code, 2, result.err)
            self.assertEqual(model.erases, [0])
            self.assertEqual(model.programs, [])
            self.assertTrue(result.manifest["sectors"][0]["erase_attempted"])
            self.assertFalse(result.manifest["sectors"][0]["erased"])
            self.assertTrue(result.manifest["protection"]["restored"])
            self.assertEqual((result.directory / "before-1.bin").read_bytes(), model.original[:4096])
            self.assertIn("outcome is uncertain", result.err)
            self.assertFalse(result.manifest["verified"])
            self.assertNotIn("PASS:", result.out)

    def test_interruption_after_erase_restores_protection_without_a_pass(self):
        def fault(model, transaction):
            if transaction["data"][0] == 0x02:
                raise KeyboardInterrupt
            return NotImplemented

        with tempfile.TemporaryDirectory() as root:
            model = NorFlash(sr1=0x1C, fault=fault)
            result = self.run_upload(root, model=model, args=["--write", "--unprotect"])
            self.assertEqual(result.code, 130, result.err)
            self.assertTrue(model.erases)
            self.assertEqual(model.sr1, 0x1C)
            self.assertEqual(result.manifest["state"], "interrupted")
            self.assertFalse(result.manifest["data_verified"])
            self.assertNotIn("PASS:", result.out)

    def test_failed_protection_restore_prevents_an_overall_pass(self):
        def fault(model, transaction):
            data = transaction["data"]
            if data[0] == 0x01 and data[1] & 0x1C:
                return b""  # Acknowledged by the adapter, ignored by the simulated flash.
            return NotImplemented

        model = NorFlash(sr1=0x1C, fault=fault)
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, model=model, args=["--write", "--unprotect"])
            self.assertEqual(result.code, 2, result.err)
            self.assertEqual(result.manifest["state"], "error")
            self.assertTrue(result.manifest["data_verified"])
            self.assertFalse(result.manifest["verified"])
            self.assertFalse(result.manifest["protection"]["restored"])
            self.assertIn("cleanup_error", result.manifest)
            self.assertIn("Cleanup incomplete", result.err)
            self.assertNotIn("PASS:", result.out)
            self.assertEqual(model.nonvolatile_sr1, 0x1C)

    def test_busy_timeout_after_erase_does_not_attempt_another_mutation(self):
        def fault(model, transaction):
            if transaction["data"][0] == 0x05 and model.erases:
                model.stuck_busy = True
            return NotImplemented

        model = NorFlash(sr1=0x1C, fault=fault)
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, model=model, args=["--write", "--unprotect"])
            self.assertEqual(result.code, 2, result.err)
            self.assertEqual(model.erases, [0])
            self.assertEqual(model.programs, [])
            self.assertEqual(model.status_writes, [(0x1C, 0)])
            self.assertFalse(result.manifest["protection"]["restored"])
            self.assertFalse(result.manifest["data_verified"])
            self.assertIn("Timed out", result.err)
            self.assertNotIn("PASS:", result.out)

    def test_backup_file_error_prevents_all_flash_mutations(self):
        save = uploader.save_bytes

        def fail_second_backup(path, data):
            if path.name == "before-2.bin":
                raise OSError("simulated disk full")
            return save(path, data)

        with tempfile.TemporaryDirectory() as root, patch.object(uploader, "save_bytes", side_effect=fail_second_backup):
            result = self.run_upload(root, model=NorFlash(sr1=0x1C), args=["--write", "--unprotect"])
            self.assertEqual(result.code, 2, result.err)
            self.assert_no_array_writes(result)
            self.assertTrue(set(result.model.commands) <= {0x03, 0x05, 0x35, 0x15, 0x9F})
            self.assertFalse(result.manifest["backup_verified"])
            self.assertFalse(result.manifest["verified"])

    def test_busy_suspended_or_wrong_identity_stops_before_array_access(self):
        for state in ("busy", "suspended", "wrong-id"):
            model = NorFlash(sr2=0x82 if state == "suspended" else 0x02)
            model.stuck_busy = state == "busy"
            if state == "wrong-id":
                model.id_bytes = bytes.fromhex("EF 40 17")
            with self.subTest(state=state), tempfile.TemporaryDirectory() as root:
                result = self.run_upload(root, model=model, args=["--write"])
                self.assertEqual(result.code, 2, result.err)
                self.assert_no_array_writes(result)
                self.assertNotIn(0x03, model.commands)

    def test_invalid_image_and_address_are_refused_before_adapter_open(self):
        for address, image in ((-1, b"x"), (4 * 1024 * 1024, b"x"), (4 * 1024 * 1024 - 1, b"xy"), (0, b"")):
            with self.subTest(address=address, length=len(image)), tempfile.TemporaryDirectory() as root:
                result = self.run_upload(root, address=address, image=image, args=["--write"])
                self.assertEqual(result.code, 2, result.err)
                result.constructor.assert_not_called()
                self.assert_no_array_writes(result)

    def test_existing_output_directory_is_refused_before_adapter_open(self):
        with tempfile.TemporaryDirectory() as root:
            directory = Path(root) / "run"
            directory.mkdir()
            sentinel = directory / "keep.bin"
            sentinel.write_bytes(b"existing data")
            result = self.run_upload(root, args=["--write"])
            self.assertEqual(result.code, 2, result.err)
            result.constructor.assert_not_called()
            self.assertEqual(sentinel.read_bytes(), b"existing data")

    def test_last_flash_byte_uses_the_correct_sector_and_24_bit_address(self):
        size = 4 * 1024 * 1024
        model = NorFlash(size=size)
        image = b"\x98\x76\x54\x32\x10\xfe\xdc"
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, model=model, address=size - len(image), image=image, args=["--write"])
            self.assertEqual(result.code, 0, result.err)
            self.assertEqual(model.erases, [size - 4096])
            self.assertEqual(model.memory[-len(image):], image)
            self.assertEqual(model.memory[:-len(image)], model.original[:-len(image)])
            self.assertEqual(result.manifest["range"], {"address": size - 4096, "length_bytes": 4096, "end_exclusive": size})

    def test_adapter_open_failure_never_issues_commands(self):
        with tempfile.TemporaryDirectory() as root:
            result = self.run_upload(root, open_error=OSError("port unavailable"), args=["--write"])
            self.assertEqual(result.code, 2, result.err)
            self.assertEqual(result.model.transactions, [])


if __name__ == "__main__":
    unittest.main()
