"""Mocked backup tests. No serial ports or physical hardware are accessed."""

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

import backup_flash as backup


class BackupTests(unittest.TestCase):
    def run_backup(self, root, *, size=521, contents=None, fault=None, args=(), open_error=None):
        directory = Path(root) / "nested" / "backup"
        memory = bytes(index % 251 for index in range(size)) if contents is None else contents
        read_pass = 0
        id_count = 0
        adapter = Mock(spec=["send"])

        def send(data, *, extra_bytes=0, cs=0, mode=0, speed=100_000, read=True):
            nonlocal read_pass, id_count
            if fault is not None:
                override = fault(data, extra_bytes, read_pass, id_count)
                if override is not NotImplemented:
                    return override
            if data == b"\x9f":
                id_count += 1
                return b"\xa5\xef\x40\x16"
            if data in (b"\x05", b"\x35", b"\x15"):
                return b"\xcc\x00"
            self.assertEqual(data[0], 0x03, "Unexpected command in read-only backup")
            self.assertEqual(len(data), 4)
            address = int.from_bytes(data[1:], "big")
            if address == 0:
                read_pass += 1
            self.assertLessEqual(len(data) + extra_bytes, 256)
            self.assertLessEqual(address + extra_bytes, len(memory))
            return b"\xaa\xbb\xcc\xdd" + memory[address:address + extra_bytes]

        adapter.send.side_effect = send
        constructor = Mock(return_value=adapter, side_effect=open_error)
        package = ModuleType("spi_adapter")
        package.SpiAdapter = constructor
        output, errors = io.StringIO(), io.StringIO()
        with (
            patch.dict(sys.modules, {"spi_adapter": package}),
            patch.object(backup, "FLASH_SIZE", size),
            redirect_stdout(output), redirect_stderr(errors),
        ):
            try:
                code = backup.main(["--port", "FAKE", "--out-dir", str(directory), *args])
            except SystemExit as error:
                code = error.code
        manifest_path = directory / "manifest.json"
        manifest = json.loads(manifest_path.read_text()) if manifest_path.exists() else None
        return SimpleNamespace(
            code=code, directory=directory, manifest=manifest, adapter=adapter,
            constructor=constructor, memory=memory, out=output.getvalue(), err=errors.getvalue(),
        )

    def test_two_reads_match_byte_for_byte_with_checked_endpoints(self):
        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(root, args=["--cs", "2", "--speed", "25000"])
            self.assertEqual(result.code, 0, result.err)
            self.assertTrue(result.manifest["verified"])
            self.assertTrue(result.manifest["requested_region_verified"])
            self.assertEqual(result.manifest["scope"], "full-chip")
            self.assertEqual(result.manifest["settings"]["read_length_bytes"], 521)
            self.assertTrue(result.manifest["byte_for_byte_match"])
            self.assertTrue(result.manifest["sha256_match"])
            self.assertEqual(result.manifest["state"], "verified")
            for record in result.manifest["passes"]:
                self.assertEqual((result.directory / record["final_file"]).read_bytes(), result.memory)
                self.assertFalse((result.directory / record["partial_file"]).exists())
                self.assertEqual(record["byte_count"], 521)
                self.assertEqual(record["sha256"], hashlib.sha256(result.memory).hexdigest())
                self.assertEqual(record["classification"], "mixed")
                for endpoint in (record["before"], record["after"]):
                    self.assertEqual(endpoint["statuses"], {"SR1": 0, "SR2": 0, "SR3": 0})
                    self.assertEqual(endpoint["jedec_id"], "EF 40 16")
                    self.assertTrue(endpoint["valid"])
            result.constructor.assert_called_once_with(port="FAKE")
            for transaction in result.adapter.send.call_args_list:
                self.assertEqual(transaction.kwargs["cs"], 2)
                self.assertEqual(transaction.kwargs["speed"], 25_000)
                self.assertEqual(transaction.kwargs["mode"], 0)
                self.assertIs(transaction.kwargs["read"], True)
            self.assertIn("PASS: Two complete backups match", result.out)

    def test_command_whitelist_and_chunk_boundaries(self):
        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(root)
            self.assertEqual(result.code, 0)
            commands = [entry.args[0] for entry in result.adapter.send.call_args_list]
            self.assertEqual(set(command[0] for command in commands), {0x03, 0x05, 0x35, 0x15, 0x9F})
            for opcode in (0x05, 0x35, 0x15, 0x9F):
                self.assertEqual(sum(command[0] == opcode for command in commands), 4)
            reads = [entry for entry in result.adapter.send.call_args_list if entry.args[0][0] == 0x03]
            self.assertEqual([entry.args[0] for entry in reads], [
                b"\x03\x00\x00\x00", b"\x03\x00\x00\xfc", b"\x03\x00\x01\xf8",
            ] * 2)
            self.assertEqual([entry.kwargs["extra_bytes"] for entry in reads], [252, 252, 17] * 2)

    def test_real_capacity_and_last_address(self):
        self.assertEqual(backup.FLASH_SIZE, 4 * 1024 * 1024)
        self.assertEqual(backup.MAX_READ_CHUNK, 252)
        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(root, size=backup.FLASH_SIZE, contents=b"\xab" * backup.FLASH_SIZE)
            self.assertEqual(result.code, 0, result.err)
            reads = [entry for entry in result.adapter.send.call_args_list if entry.args[0][0] == 0x03]
            self.assertEqual(reads[-1].args[0], b"\x03\x3f\xff\xf0")
            self.assertEqual(reads[-1].kwargs["extra_bytes"], 16)
            self.assertIn("Minimum SPI wire time: 11.4 minutes", result.out)

    def test_partial_prefix_stops_at_requested_boundary_for_both_reads(self):
        for length_arg, expected_length in (("1", 1), ("252", 252), ("253", 253), ("0x101", 257)):
            with self.subTest(length=length_arg), tempfile.TemporaryDirectory() as root:
                result = self.run_backup(root, args=["--length", length_arg])
                self.assertEqual(result.code, 0, result.err)
                self.assertEqual(result.manifest["state"], "partial-verified")
                self.assertEqual(result.manifest["scope"], "partial-region")
                self.assertFalse(result.manifest["verified"])
                self.assertTrue(result.manifest["requested_region_verified"])
                self.assertEqual(result.manifest["settings"]["start_address"], 0)
                self.assertEqual(result.manifest["settings"]["read_length_bytes"], expected_length)
                for record in result.manifest["passes"]:
                    self.assertTrue(record["complete"])
                    self.assertEqual(record["byte_count"], expected_length)
                    self.assertEqual(
                        (result.directory / record["final_file"]).read_bytes(),
                        result.memory[:expected_length],
                    )
                reads = [entry for entry in result.adapter.send.call_args_list if entry.args[0][0] == 0x03]
                pass_count = (expected_length + 251) // 252
                self.assertEqual(len(reads), pass_count * 2)
                for pass_reads in (reads[:pass_count], reads[pass_count:]):
                    self.assertEqual(int.from_bytes(pass_reads[0].args[0][1:], "big"), 0)
                    for transaction in pass_reads:
                        address = int.from_bytes(transaction.args[0][1:], "big")
                        self.assertLessEqual(address + transaction.kwargs["extra_bytes"], expected_length)
                    last = pass_reads[-1]
                    self.assertEqual(
                        int.from_bytes(last.args[0][1:], "big") + last.kwargs["extra_bytes"],
                        expected_length,
                    )
                self.assertIn("Partial inspection passed. This is not a full-chip backup", result.out)
                self.assertNotIn("PASS: Two complete backups", result.out)

    def test_128_kib_inspection_reports_its_wire_time_and_leaves_rest_unread(self):
        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(
                root, size=backup.FLASH_SIZE, contents=b"\xab" * backup.FLASH_SIZE,
                args=["--length", "131072"],
            )
            self.assertEqual(result.code, 0, result.err)
            self.assertIn("Minimum SPI wire time: 21.3 seconds", result.out)
            self.assertIn("131,072 of 4,194,304 bytes", result.out)
            self.assertFalse(result.manifest["verified"])
            self.assertTrue(result.manifest["requested_region_verified"])
            self.assertEqual((result.directory / "read-1.bin").stat().st_size, 131072)
            reads = [entry for entry in result.adapter.send.call_args_list if entry.args[0][0] == 0x03]
            self.assertEqual(reads[-1].args[0], b"\x03\x01\xff\xe0")
            self.assertEqual(reads[-1].kwargs["extra_bytes"], 32)

    def test_explicit_capacity_still_makes_a_full_backup(self):
        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(root, args=["--length", "521"])
            self.assertEqual(result.code, 0)
            self.assertEqual(result.manifest["state"], "verified")
            self.assertEqual(result.manifest["scope"], "full-chip")
            self.assertTrue(result.manifest["verified"])
            self.assertTrue(result.manifest["requested_region_verified"])
            self.assertIn("PASS: Two complete backups", result.out)

    def test_invalid_length_is_refused_before_directory_or_adapter(self):
        for length in ("0", "-1", str(backup.FLASH_SIZE + 1), "not-a-count"):
            with self.subTest(length=length), tempfile.TemporaryDirectory() as root:
                result = self.run_backup(
                    root, size=backup.FLASH_SIZE, contents=b"", args=["--length", length]
                )
                self.assertEqual(result.code, 2)
                result.constructor.assert_not_called()
                result.adapter.send.assert_not_called()
                self.assertFalse(result.directory.exists())
                self.assertIsNone(result.manifest)

    def test_failed_partial_inspection_keeps_only_the_available_prefix(self):
        def fault(data, count, pass_number, id_number):
            return None if data == b"\x03\x00\x00\xfc" else NotImplemented

        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(root, fault=fault, args=["--length", "400"])
            self.assertEqual(result.code, 2)
            self.assertEqual(result.manifest["scope"], "partial-region")
            self.assertEqual(result.manifest["state"], "error")
            self.assertFalse(result.manifest["verified"])
            self.assertFalse(result.manifest["requested_region_verified"])
            self.assertEqual(result.manifest["settings"]["read_length_bytes"], 400)
            record = result.manifest["passes"][0]
            self.assertFalse(record["complete"])
            self.assertEqual(record["byte_count"], 252)
            self.assertEqual((result.directory / "read-1.bin.partial").read_bytes(), result.memory[:252])
            self.assertFalse((result.directory / "read-1.bin").exists())
            self.assertNotIn("PASS:", result.out)

    def test_uniform_dump_classifications_are_recorded(self):
        for value, label in ((0, "all-00"), (255, "all-FF")):
            with self.subTest(value=value), tempfile.TemporaryDirectory() as root:
                result = self.run_backup(root, size=256, contents=bytes([value]) * 256)
                self.assertEqual(result.code, 0)
                self.assertEqual([record["classification"] for record in result.manifest["passes"]], [label] * 2)

    def test_busy_and_suspended_states_are_refused_without_array_reads(self):
        for opcode, status, message in ((b"\x05", 1, "BUSY"), (b"\x35", 128, "suspended")):
            def fault(data, count, pass_number, id_number):
                return bytes([0, status]) if data == opcode else NotImplemented

            with self.subTest(message=message), tempfile.TemporaryDirectory() as root:
                result = self.run_backup(root, fault=fault)
                self.assertEqual(result.code, 2)
                self.assertEqual(result.manifest["state"], "refused")
                self.assertFalse(result.manifest["verified"])
                self.assertIn(message, result.err)
                self.assertFalse(any(entry.args[0][0] == 0x03 for entry in result.adapter.send.call_args_list))

    def test_wrong_identity_is_refused_before_any_data_read(self):
        def fault(data, count, pass_number, id_number):
            return b"\x00\xef\x40\x17" if data == b"\x9f" else NotImplemented

        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(root, fault=fault)
            self.assertEqual(result.code, 2)
            self.assertEqual(result.manifest["state"], "refused")
            self.assertEqual(result.manifest["passes"][0]["before"]["jedec_id"], "EF 40 17")
            self.assertFalse(any(entry.args[0][0] == 0x03 for entry in result.adapter.send.call_args_list))

    def test_late_endpoint_failure_preserves_completed_dump_and_fails(self):
        def fault(data, count, pass_number, id_number):
            if data == b"\x9f" and id_number == 1:
                return b"\x00\x00\x00\x00"
            return NotImplemented

        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(root, fault=fault)
            self.assertEqual(result.code, 2)
            self.assertFalse(result.manifest["verified"])
            self.assertTrue(result.manifest["passes"][0]["complete"])
            self.assertEqual((result.directory / "read-1.bin").read_bytes(), result.memory)
            self.assertFalse((result.directory / "read-2.bin").exists())

    def test_mismatch_preserves_both_complete_dumps(self):
        def fault(data, count, pass_number, id_number):
            if data[0] == 0x03 and pass_number == 1 and data[1:] == b"\x00\x00\x00":
                return b"\x00" * 4 + b"\xff" * count
            return NotImplemented

        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(root, fault=fault)
            self.assertEqual(result.code, 1)
            self.assertFalse(result.manifest["verified"])
            self.assertEqual(result.manifest["state"], "mismatch")
            self.assertFalse(result.manifest["byte_for_byte_match"])
            self.assertFalse(result.manifest["sha256_match"])
            self.assertEqual((result.directory / "read-1.bin").stat().st_size, 521)
            self.assertEqual((result.directory / "read-2.bin").stat().st_size, 521)

    def test_failed_transfer_preserves_only_valid_partial_bytes(self):
        for invalid in (None, b"\x00" * 8):
            def fault(data, count, pass_number, id_number):
                if data[0] == 0x03 and data[1:] == b"\x00\x00\xfc":
                    return invalid
                return NotImplemented

            with self.subTest(invalid=invalid), tempfile.TemporaryDirectory() as root:
                result = self.run_backup(root, fault=fault)
                self.assertEqual(result.code, 2)
                record = result.manifest["passes"][0]
                self.assertEqual(result.manifest["state"], "error")
                self.assertEqual(record["byte_count"], 252)
                self.assertFalse(record["complete"])
                self.assertEqual((result.directory / "read-1.bin.partial").read_bytes(), result.memory[:252])
                self.assertFalse((result.directory / "read-1.bin").exists())

    def test_keyboard_interrupt_preserves_partial_data_and_manifest(self):
        def fault(data, count, pass_number, id_number):
            if data[0] == 0x03 and data[1:] == b"\x00\x00\xfc":
                raise KeyboardInterrupt
            return NotImplemented

        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(root, fault=fault)
            self.assertEqual(result.code, 130)
            self.assertEqual(result.manifest["state"], "interrupted")
            self.assertEqual(result.manifest["passes"][0]["byte_count"], 252)
            self.assertEqual((result.directory / "read-1.bin.partial").read_bytes(), result.memory[:252])

    def test_second_pass_interrupt_keeps_first_complete_backup(self):
        def fault(data, count, pass_number, id_number):
            if data[0] == 0x03 and pass_number == 2 and data[1:] == b"\x00\x00\xfc":
                raise KeyboardInterrupt
            return NotImplemented

        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(root, fault=fault)
            self.assertEqual(result.code, 130)
            self.assertEqual(result.manifest["state"], "interrupted")
            first, second = result.manifest["passes"]
            self.assertTrue(first["complete"])
            self.assertFalse(second["complete"])
            self.assertEqual((result.directory / "read-1.bin").read_bytes(), result.memory)
            self.assertEqual((result.directory / "read-2.bin.partial").read_bytes(), result.memory[:252])
            self.assertFalse(result.manifest["verified"])

    def test_open_error_is_recorded_without_spi_commands(self):
        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(root, open_error=OSError("unavailable"))
            self.assertEqual(result.code, 2)
            self.assertEqual(result.manifest["state"], "error")
            self.assertEqual(result.manifest["error"]["stage"], "opening adapter")
            result.adapter.send.assert_not_called()

    def test_existing_directory_is_refused_before_adapter_open(self):
        with tempfile.TemporaryDirectory() as root:
            directory = Path(root) / "nested" / "backup"
            directory.mkdir(parents=True)
            sentinel = directory / "read-1.bin"
            sentinel.write_bytes(b"keep this")
            result = self.run_backup(root)
            self.assertEqual(result.code, 2)
            result.constructor.assert_not_called()
            self.assertEqual(sentinel.read_bytes(), b"keep this")
            self.assertFalse((directory / "manifest.json").exists())

    def test_short_status_response_fails_before_data_reads(self):
        def fault(data, count, pass_number, id_number):
            return b"\x00" if data == b"\x35" else NotImplemented

        with tempfile.TemporaryDirectory() as root:
            result = self.run_backup(root, fault=fault)
            self.assertEqual(result.code, 2)
            self.assertIn("Status command 35", result.err)
            self.assertFalse(any(entry.args[0][0] == 0x03 for entry in result.adapter.send.call_args_list))


if __name__ == "__main__":
    unittest.main()
