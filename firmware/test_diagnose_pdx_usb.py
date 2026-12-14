"""Check fixed USB BOT diagnostics without PyUSB or physical hardware."""

from array import array
from contextlib import contextmanager, redirect_stderr, redirect_stdout
import io
import struct
import sys
from types import ModuleType, SimpleNamespace
import unittest
from unittest.mock import Mock, patch

import diagnose_pdx_usb as diagnostic


INQUIRY = bytes.fromhex("12 00 00 00 24 00")


class BotDevice:
    """Supply BOT data/CSW packets and reject control or recovery operations."""

    def __init__(self, *, payload=None, status=0, residue=None, signature=b"USBS", tag_offset=0, csw_size=13):
        self.payload = payload
        self.status = status
        self.residue = residue
        self.signature = signature
        self.tag_offset = tag_offset
        self.csw_size = csw_size
        self.writes = []
        self.reads = []
        self.queue = []
        self.reported_write_size = 31
        self.read_error = None

    def write(self, endpoint, data, timeout):
        data = bytes(data)
        self.writes.append((endpoint, data, timeout))
        assert len(data) == 31, "BOT CBW must contain exactly 31 bytes"
        signature, tag, count, flags, lun, cdb_size, cdb = struct.unpack("<4sIIBBB16s", data)
        assert signature == b"USBC"
        assert flags == 0x80 and lun == 0
        assert cdb_size in (6, 10, 12, 16)
        assert cdb[cdb_size:] == bytes(16 - cdb_size)
        payload = self.payload(cdb[:cdb_size], count) if callable(self.payload) else (
            bytes(index % 251 for index in range(count)) if self.payload is None else self.payload
        )
        residue = count - len(payload) if self.residue is None else self.residue
        csw = struct.pack("<4sIIB", self.signature, tag + self.tag_offset, residue, self.status)
        csw = csw[:self.csw_size] if self.csw_size <= 13 else csw + bytes(self.csw_size - 13)
        self.queue.extend((payload, csw) if count else (csw,))
        return self.reported_write_size

    def read(self, endpoint, count, timeout):
        self.reads.append((endpoint, count, timeout))
        if self.read_error is not None:
            raise self.read_error
        return array("B", self.queue.pop(0))

    def reset(self):
        raise AssertionError("A read-only diagnostic must not reset the device")

    def set_configuration(self, *args, **kwargs):
        raise AssertionError("A read-only diagnostic must not change the active configuration")

    def clear_halt(self, *args, **kwargs):
        raise AssertionError("Transport errors must not trigger automatic endpoint recovery")


class InterfaceDevice:
    def __init__(self, *, kernel_active=False):
        self.kernel_active = kernel_active
        self.detached = []
        self.attached = []

    def is_kernel_driver_active(self, interface):
        return self.kernel_active

    def detach_kernel_driver(self, interface):
        self.detached.append(interface)
        self.kernel_active = False

    def attach_kernel_driver(self, interface):
        self.attached.append(interface)
        self.kernel_active = True

    def reset(self):
        raise AssertionError("No USB reset is permitted")

    def set_configuration(self, *args, **kwargs):
        raise AssertionError("No USB configuration change is permitted")


class Interface:
    def __init__(self, *, number=0, alternate=0, kind=8, subclass=6, protocol=0x50, endpoints=None):
        self.bInterfaceNumber = number
        self.bAlternateSetting = alternate
        self.bInterfaceClass = kind
        self.bInterfaceSubClass = subclass
        self.bInterfaceProtocol = protocol
        self.endpoints = endpoints if endpoints is not None else [
            SimpleNamespace(bEndpointAddress=0x02, bmAttributes=2),
            SimpleNamespace(bEndpointAddress=0x81, bmAttributes=2),
        ]

    def __iter__(self):
        return iter(self.endpoints)


class Configuration:
    def __init__(self, interface=None):
        self.interface = Interface() if interface is None else interface

    def __getitem__(self, key):
        if key != (self.interface.bInterfaceNumber, self.interface.bAlternateSetting):
            raise KeyError(key)
        return self.interface


class DiagnosticDevice(BotDevice, InterfaceDevice):
    def __init__(self):
        BotDevice.__init__(self, payload=self.response)
        InterfaceDevice.__init__(self)
        self.idVendor, self.idProduct = diagnostic.TARGET_VID, diagnostic.TARGET_PID
        self.bus, self.address = 1, 2
        self.bcdUSB, self.bcdDevice = 0x0200, 0x0100
        self.configuration_reads = 0
        self.control_reads = []
        self.alternate = b"\x00"

    def get_active_configuration(self):
        self.configuration_reads += 1
        return Configuration()

    def ctrl_transfer(self, request_type, request, value, index, length, timeout):
        packet = (request_type, request, value, index, length, timeout)
        self.control_reads.append(packet)
        assert packet[:5] == (0x81, 0x0A, 0, 0, 1), "Only GET_INTERFACE is permitted"
        return self.alternate

    def set_interface_altsetting(self, *args, **kwargs):
        raise AssertionError("The diagnostic must not change the alternate setting")

    def response(self, cdb, count):
        if cdb[0] == 0xE4 and cdb[3:5] == b"\x07\xf0":
            return diagnostic.EXPECTED_VERSION
        if cdb[0] == 0xE0:
            data = bytearray(128)
            data[126] = 0x5A if cdb[2] == 0 else 0xA5
            data[127] = sum(data[4:127]) & 255
            return bytes(data)
        if cdb[0] == 0x25:
            return struct.pack(">II", 4095, 512)
        return bytes(count)


class PresenceDevice(DiagnosticDevice):
    def __init__(self, *, value=0x04, version_data=None, candidate_data=None,
                 version_status=0, candidate_status=0):
        super().__init__()
        self.version_data = diagnostic.EXPECTED_VERSION if version_data is None else version_data
        self.candidate_data = bytes([value]) if candidate_data is None else candidate_data
        self.version_status = version_status
        self.candidate_status = candidate_status

    def response(self, cdb, count):
        if cdb[0] == 0xE4 and cdb[3:5] == b"\x07\xf0":
            return self.version_data
        if cdb[0] == 0xE4 and cdb[3:5] == b"\xc6\x50":
            return self.candidate_data
        if cdb == diagnostic.REQUEST_SENSE_CDB:
            return bytes(18)
        raise AssertionError(f"Unexpected command in presence-only mode: {cdb.hex()}")

    def write(self, endpoint, data, timeout):
        cdb = bytes(data)[15:]
        if cdb[:5] == b"\xe4\x06\x50\x07\xf0":
            self.status = self.version_status
        elif cdb[:5] == b"\xe4\x01\x50\xc6\x50":
            self.status = self.candidate_status
        else:
            self.status = 0
        return super().write(endpoint, data, timeout)


@contextmanager
def fake_usb_util():
    package = ModuleType("usb")
    package.__path__ = []
    utility = ModuleType("usb.util")
    utility.claim_interface = Mock()
    utility.release_interface = Mock()
    utility.dispose_resources = Mock()
    package.util = utility
    with patch.dict(sys.modules, {"usb": package, "usb.util": utility}), redirect_stderr(io.StringIO()):
        yield utility


class BotTransportTests(unittest.TestCase):
    def transport(self, device):
        return diagnostic.BotTransport(device, out_endpoint=0x02, in_endpoint=0x81, timeout_ms=765)

    def test_exact_31_byte_cbw_frame_and_separate_data_and_csw_reads(self):
        device = BotDevice()
        transport = self.transport(device)
        result = transport.read(INQUIRY, 36)
        expected = struct.pack("<4sIIBBB16s", b"USBC", 1, 36, 0x80, 0, 6, INQUIRY.ljust(16, b"\x00"))
        self.assertEqual(device.writes, [(0x02, expected, 765)])
        self.assertEqual(device.reads, [(0x81, 36, 765), (0x81, 13, 765)])
        self.assertEqual(result.cdb, INQUIRY)
        self.assertEqual(result.data, bytes(range(36)))
        self.assertEqual((result.status, result.residue, result.tag), (0, 0, 1))
        self.assertFalse(transport.desynchronized)

    def test_each_transaction_uses_a_new_tag(self):
        device = BotDevice()
        transport = self.transport(device)
        first = transport.read(INQUIRY, 36)
        second = transport.read(INQUIRY, 36)
        self.assertEqual((first.tag, second.tag), (1, 2))
        self.assertEqual([struct.unpack_from("<I", data, 4)[0] for _, data, _ in device.writes], [1, 2])

    def test_short_data_is_accepted_only_with_matching_residue(self):
        transport = self.transport(BotDevice(payload=b"abcd", residue=32))
        result = transport.read(INQUIRY, 36)
        self.assertEqual((result.data, result.residue, result.status), (b"abcd", 32, 0))
        self.assertFalse(transport.desynchronized)

    def test_command_failure_is_returned_to_the_caller_for_request_sense(self):
        transport = self.transport(BotDevice(payload=b"", residue=36, status=1))
        result = transport.read(INQUIRY, 36)
        self.assertEqual((result.data, result.residue, result.status), (b"", 36, 1))
        self.assertFalse(transport.desynchronized)

    def test_zero_data_tur_skips_the_data_stage_and_reads_only_the_csw(self):
        device = BotDevice()
        transport = self.transport(device)
        result = transport.read(bytes(6), 0)
        expected = struct.pack("<4sIIBBB16s", b"USBC", 1, 0, 0x80, 0, 6, bytes(16))
        self.assertEqual(device.writes, [(0x02, expected, 765)])
        self.assertEqual(device.reads, [(0x81, 13, 765)])
        self.assertEqual((result.data, result.status, result.residue), (b"", 0, 0))
        self.assertFalse(transport.desynchronized)

    def test_bad_csw_or_data_count_desynchronizes_and_blocks_retry(self):
        for settings in (
            {"signature": b"FAIL"}, {"tag_offset": 1}, {"csw_size": 12}, {"csw_size": 14},
            {"status": 2}, {"status": 3}, {"payload": b"a", "residue": 0},
            {"payload": b"a" * 37, "residue": 0}, {"payload": b"", "residue": 37},
        ):
            with self.subTest(settings=settings):
                device = BotDevice(**settings)
                transport = self.transport(device)
                with self.assertRaises(diagnostic.TransportError):
                    transport.read(INQUIRY, 36)
                self.assertTrue(transport.desynchronized)
                count = len(device.writes)
                with self.assertRaises(diagnostic.TransportError):
                    transport.read(INQUIRY, 36)
                self.assertEqual(len(device.writes), count)

    def test_short_cbw_write_stops_before_any_data_read(self):
        device = BotDevice()
        device.reported_write_size = 30
        transport = self.transport(device)
        with self.assertRaises(diagnostic.TransportError):
            transport.read(INQUIRY, 36)
        self.assertTrue(transport.desynchronized)
        self.assertEqual(device.reads, [])

    def test_usb_read_error_stops_without_reset_or_endpoint_recovery(self):
        device = BotDevice()
        device.read_error = OSError("simulated USB read failure")
        transport = self.transport(device)
        with self.assertRaises(diagnostic.TransportError):
            transport.read(INQUIRY, 36)
        self.assertTrue(transport.desynchronized)
        self.assertEqual(len(device.writes), 1)


class ReadSpecificationTests(unittest.TestCase):
    def test_fixed_e4_specs_use_the_read_selector_and_exact_six_byte_cdb(self):
        expected = {
            (0x07F0, 6), (0xC656, 1), (0x0A89, 1), (0x0A2A, 1), (0x0B27, 7),
            (0x0B62, 1), (0xB480, 1), (0x0B3B, 1), (0x0B8C, 1),
            (0x0864, 4), (0x0872, 1), (0x0894, 1), (0x08B6, 1), (0x08D8, 1),
            (0x05CE, 1), (0x05B5, 1), (0x0006, 1),
        }
        self.assertEqual({(spec.address, spec.length) for spec in diagnostic.READ_SPECS}, expected)
        for spec in diagnostic.READ_SPECS:
            with self.subTest(name=spec.name):
                cdb = diagnostic.build_e4_cdb(spec)
                self.assertEqual(cdb, bytes((0xE4, spec.length, 0x50, spec.address >> 8, spec.address & 255, 0)))
                device = BotDevice()
                result = diagnostic.BotTransport(device, 0x02, 0x81).read(cdb, spec.length)
                self.assertEqual(len(result.data), spec.length)
                self.assertEqual(device.writes[0][1][15], 0xE4)
                self.assertEqual(device.writes[0][1][17], 0x50)

    def test_unlisted_register_addresses_and_lengths_are_rejected(self):
        original = diagnostic.READ_SPECS[0]
        for address, length in ((0, original.length), (original.address, original.length + 1), (0xFFFF, 255)):
            with self.subTest(address=address, length=length):
                spec = diagnostic.ReadSpec(original.name, address, length)
                with self.assertRaises((ValueError, diagnostic.SetupError)):
                    diagnostic.build_e4_cdb(spec)

    def test_e0_reads_are_limited_to_the_two_primary_configuration_tables(self):
        for index in (0, 1):
            self.assertEqual(diagnostic.build_e0_cdb(index), bytes((0xE0, 0x50, index, 0, 0, 0)))
        for index in (-1, 2, True, "0"):
            with self.subTest(index=index), self.assertRaises(ValueError):
                diagnostic.build_e0_cdb(index)

    def test_primary_config_marker_checksum_and_excluded_header_bytes(self):
        table = bytearray(b"\xff" * 4 + b"\x01" + bytes(120) + b"\x80\x5a\xdb")
        checks = diagnostic.validate_config_table(table)
        self.assertTrue(checks["valid"])
        self.assertEqual(checks["calculated_checksum"], 0xDB)
        table[:4] = bytes(4)
        self.assertTrue(diagnostic.validate_config_table(table)["valid"])
        table[127] = 0
        self.assertFalse(diagnostic.validate_config_table(table)["checksum_valid"])
        table[126], table[127] = 0xA5, 0x26
        checks = diagnostic.validate_config_table(table)
        self.assertFalse(checks["valid"])
        self.assertFalse(checks["marker_valid"])
        self.assertTrue(checks["checksum_valid"])
        self.assertFalse(diagnostic.validate_config_table(b"\xff" * 128)["valid"])
        for length in (0, 127, 129):
            with self.subTest(length=length), self.assertRaises(ValueError):
                diagnostic.validate_config_table(bytes(length))


class DeviceSelectionTests(unittest.TestCase):
    def device(self, *, bus=1, address=2, vid=None, pid=None):
        return SimpleNamespace(
            idVendor=diagnostic.TARGET_VID if vid is None else vid,
            idProduct=diagnostic.TARGET_PID if pid is None else pid,
            bus=bus, address=address,
        )

    def test_single_target_is_selected_and_unrelated_devices_are_ignored(self):
        wanted = self.device()
        unrelated = self.device(vid=0x1234)
        self.assertIs(diagnostic.select_device([unrelated, wanted]), wanted)

    def test_ambiguous_targets_require_explicit_bus_or_address(self):
        first, second = self.device(), self.device(bus=3, address=4)
        with self.assertRaises(diagnostic.SetupError):
            diagnostic.select_device([first, second])
        self.assertIs(diagnostic.select_device([first, second], bus=3, address=4), second)

    def test_missing_target_is_refused(self):
        with self.assertRaises(diagnostic.SetupError):
            diagnostic.select_device([])


class InterfaceOwnershipTests(unittest.TestCase):
    def test_default_never_detaches_and_releases_after_a_body_error(self):
        device = InterfaceDevice()
        with fake_usb_util() as utility:
            with self.assertRaisesRegex(RuntimeError, "body failure"):
                with diagnostic.claim_interface(device):
                    raise RuntimeError("body failure")
            utility.claim_interface.assert_called_once_with(device, 0)
            utility.release_interface.assert_called_once_with(device, 0)
        self.assertEqual(device.detached, [])
        self.assertEqual(device.attached, [])

    def test_kernel_detach_requires_the_explicit_option_and_is_reversed(self):
        device = InterfaceDevice(kernel_active=True)
        with fake_usb_util() as utility:
            with self.assertRaisesRegex(RuntimeError, "body failure"):
                with diagnostic.claim_interface(device, detach_kernel_driver=True):
                    raise RuntimeError("body failure")
            utility.claim_interface.assert_called_once_with(device, 0)
            utility.release_interface.assert_called_once_with(device, 0)
        self.assertEqual(device.detached, [0])
        self.assertEqual(device.attached, [0])

    def test_default_does_not_detach_an_active_kernel_driver(self):
        device = InterfaceDevice(kernel_active=True)
        with fake_usb_util():
            try:
                with diagnostic.claim_interface(device):
                    pass
            except diagnostic.SetupError:
                pass
        self.assertEqual(device.detached, [])
        self.assertEqual(device.attached, [])

    def test_failed_claim_reattaches_a_deliberately_detached_driver(self):
        device = InterfaceDevice(kernel_active=True)
        with fake_usb_util() as utility:
            utility.claim_interface.side_effect = OSError("claim failed")
            with self.assertRaises((OSError, diagnostic.SetupError)):
                with diagnostic.claim_interface(device, detach_kernel_driver=True):
                    self.fail("A failed claim must not enter the context")
            utility.release_interface.assert_not_called()
            utility.dispose_resources.assert_called_once_with(device)
        self.assertEqual(device.detached, [0])
        self.assertEqual(device.attached, [0])

    def test_failed_release_still_reattaches_and_disposes(self):
        device = InterfaceDevice(kernel_active=True)
        with fake_usb_util() as utility:
            utility.release_interface.side_effect = OSError("release failed")
            with self.assertRaises(diagnostic.SetupError):
                with diagnostic.claim_interface(device, detach_kernel_driver=True):
                    pass
            utility.dispose_resources.assert_called_once_with(device)
        self.assertEqual(device.attached, [0])


class InterfaceDescriptorTests(unittest.TestCase):
    def test_existing_bot_interface_and_endpoint_directions_are_used(self):
        interface = Interface()
        result = diagnostic.validate_interface(Configuration(interface))
        self.assertIs(result[0], interface)
        self.assertEqual(result[1:], (0x02, 0x81))

    def test_wrong_class_subclass_protocol_and_alternate_are_refused(self):
        for settings in ({"kind": 0xFF}, {"subclass": 1}, {"protocol": 0x62}, {"alternate": 1}, {"number": 1}):
            with self.subTest(settings=settings):
                with self.assertRaises(diagnostic.SetupError):
                    diagnostic.validate_interface(Configuration(Interface(**settings)))

    def test_extra_nonbulk_zero_and_duplicate_direction_endpoints_are_refused(self):
        endpoint = lambda address, kind=2: SimpleNamespace(bEndpointAddress=address, bmAttributes=kind)
        for endpoints in (
            [endpoint(0x02)],
            [endpoint(0x02), endpoint(0x81), endpoint(0x83)],
            [endpoint(0x02), endpoint(0x81, 3)],
            [endpoint(0), endpoint(0x81)],
            [endpoint(0x02), endpoint(0x80)],
            [endpoint(0x81), endpoint(0x83)],
            [endpoint(0x02), endpoint(0x04)],
        ):
            with self.subTest(endpoints=endpoints):
                with self.assertRaises(diagnostic.SetupError):
                    diagnostic.validate_interface(Configuration(Interface(endpoints=endpoints)))


class DiagnosticCommandTests(unittest.TestCase):
    def run_commands(self, device, *, probe_media=False, verbose=False):
        output = io.StringIO()
        transport = diagnostic.BotTransport(device, 0x02, 0x81)
        with redirect_stdout(output):
            code = diagnostic.run_diagnostics(transport, probe_media=probe_media, verbose=verbose)
        commands = [(packet[15:15 + packet[14]], struct.unpack_from("<I", packet, 8)[0])
                    for _, packet, _ in device.writes]
        return SimpleNamespace(code=code, out=output.getvalue(), commands=commands, transport=transport)

    def test_default_diagnostic_sequence_contains_only_fixed_read_commands(self):
        device = DiagnosticDevice()
        result = self.run_commands(device)
        self.assertEqual(result.code, 0, result.out)
        allowed = {(INQUIRY, 36)}
        allowed.update((diagnostic.build_e4_cdb(spec), spec.length) for spec in diagnostic.READ_SPECS)
        if hasattr(diagnostic, "build_e0_cdb"):
            allowed.update((diagnostic.build_e0_cdb(index), 128) for index in (0, 1))
        self.assertEqual(set(result.commands), allowed)
        self.assertEqual(len(result.commands), len(allowed))
        self.assertNotIn(0x00, [cdb[0] for cdb, _ in result.commands])
        self.assertNotIn(0x25, [cdb[0] for cdb, _ in result.commands])

    def test_known_hddpc_patch_is_reported_without_changing_the_command_sequence(self):
        baseline = self.run_commands(DiagnosticDevice())
        for verbose in (False, True):
            device = DiagnosticDevice()
            original_response = device.response
            device.payload = lambda cdb, count: (
                diagnostic.HDDPC_PATCH_VERSION if cdb == b"\xe4\x06\x50\x07\xf0\x00"
                else original_response(cdb, count)
            )
            with self.subTest(verbose=verbose):
                result = self.run_commands(device, verbose=verbose)
                self.assertEqual(result.code, 0, result.out)
                self.assertEqual(result.commands, baseline.commands)
                self.assertIn("PASS: Controller reports known experimental startup-HDDPC patch", result.out)
                self.assertIn("firmware version 260129_00_00_00", result.out)
                self.assertNotIn("MISMATCH", result.out)
                if verbose:
                    self.assertIn("does not prove the complete image hash", result.out)

    def test_unknown_control_image_marker_is_not_reported_as_known(self):
        device = DiagnosticDevice()
        original_response = device.response
        device.payload = lambda cdb, count: (
            bytes.fromhex("25 01 29 00 00 00") if cdb == b"\xe4\x06\x50\x07\xf0\x00"
            else original_response(cdb, count)
        )
        result = self.run_commands(device)
        self.assertIn("MISMATCH: Controller reports firmware version 250129_00_00_00", result.out)
        self.assertNotIn("PASS: Controller reports", result.out)

    def test_initialization_patch_is_known_without_changing_default_commands(self):
        baseline = self.run_commands(DiagnosticDevice())
        device = DiagnosticDevice()
        original_response = device.response
        device.payload = lambda cdb, count: (
            diagnostic.INIT_PATCH_VERSION if cdb == b"\xe4\x06\x50\x07\xf0\x00"
            else original_response(cdb, count)
        )
        result = self.run_commands(device)
        self.assertEqual(result.code, 0, result.out)
        self.assertEqual(result.commands, baseline.commands)
        self.assertIn("PASS: Controller reports known experimental vendor initialization patch", result.out)
        self.assertIn("firmware version 270129_00_00_00", result.out)
        self.assertNotIn("MISMATCH", result.out)

    def test_optional_media_probe_runs_one_tur_capacity_and_final_hddpc_read(self):
        result = self.run_commands(DiagnosticDevice(), probe_media=True)
        self.assertEqual(result.code, 0, result.out)
        opcodes = [cdb[0] for cdb, _ in result.commands]
        self.assertEqual(opcodes.count(0), 1)
        self.assertEqual(opcodes.count(0x25), 1)
        hddpc = next(spec for spec in diagnostic.READ_SPECS if spec.address == 0xC656)
        self.assertEqual(result.commands[-1], (diagnostic.build_e4_cdb(hddpc), 1))
        self.assertEqual([count for cdb, count in result.commands if cdb[0] == 0], [0])
        self.assertEqual([count for cdb, count in result.commands if cdb[0] == 0x25], [8])
        self.assertTrue(set(opcodes) <= {0x12, 0xE4, 0xE0, 0x00, 0x25})
        self.assertIn("Capacity=2097152 bytes; 4096 blocks of 512 bytes", result.out)

    def test_not_ready_requests_sense_once_skips_capacity_and_rereads_control(self):
        device = DiagnosticDevice()
        write = device.write

        def failed_readiness(endpoint, data, timeout):
            device.status = 1 if bytes(data)[15] in (0, 3) else 0
            return write(endpoint, data, timeout)

        with patch.object(device, "write", side_effect=failed_readiness):
            result = self.run_commands(device, probe_media=True)
        self.assertEqual(result.code, 1)
        opcodes = [cdb[0] for cdb, _ in result.commands]
        self.assertEqual(opcodes.count(0), 1)
        self.assertEqual(opcodes.count(3), 1)
        self.assertNotIn(0x25, opcodes)
        self.assertEqual(opcodes[-1], 0xE4)
        self.assertIn("no recursive sense request", result.out)

    def test_readiness_phase_error_stops_without_a_control_reread(self):
        device = DiagnosticDevice()
        write = device.write

        def phase_error(endpoint, data, timeout):
            device.status = 2 if bytes(data)[15] == 0 else 0
            return write(endpoint, data, timeout)

        with patch.object(device, "write", side_effect=phase_error), self.assertRaises(diagnostic.TransportError):
            self.run_commands(device, probe_media=True)
        self.assertEqual(device.writes[-1][1][15], 0)

    def test_capacity_zero_block_size_and_rc10_limit_are_not_invented_capacities(self):
        for last_lba, block_size, code, text in (
            (4095, 0, 1, "zero block size; no capacity is inferred"),
            (0xFFFFFFFF, 512, 0, "READ CAPACITY(10) limit reached"),
        ):
            device = DiagnosticDevice()
            device.payload = lambda cdb, count: (
                struct.pack(">II", last_lba, block_size) if cdb[0] == 0x25
                else DiagnosticDevice.response(device, cdb, count)
            )
            with self.subTest(last_lba=last_lba, block_size=block_size):
                result = self.run_commands(device, probe_media=True)
                self.assertEqual(result.code, code, result.out)
                self.assertIn(text, result.out)
                self.assertNotIn("  Capacity=", result.out)
                self.assertNotIn(0x9E, [cdb[0] for cdb, _ in result.commands])


class VersionOnlyTests(unittest.TestCase):
    def run_version(self, device):
        output = io.StringIO()
        transport = diagnostic.BotTransport(device, 0x02, 0x81)
        with redirect_stdout(output):
            code = diagnostic.run_version_check(transport)
        commands = [(packet[15:15 + packet[14]], struct.unpack_from("<I", packet, 8)[0])
                    for _, packet, _ in device.writes]
        return SimpleNamespace(code=code, out=output.getvalue(), commands=commands)

    def test_one_fixed_version_read_reports_stock_or_marker_without_a_gate(self):
        for data, reported in ((diagnostic.EXPECTED_VERSION, "240129_00_00_00"),
                               (bytes.fromhex("25 01 29 00 00 00"), "250129_00_00_00")):
            with self.subTest(data=data):
                result = self.run_version(PresenceDevice(version_data=data))
                self.assertEqual(result.code, 0, result.out)
                self.assertEqual(result.commands, [(b"\xe4\x06\x50\x07\xf0\x00", 6)])
                self.assertIn(f"Reported firmware version: {reported}", result.out)
                self.assertIn(f"Raw version bytes: {data.hex(' ').upper()}", result.out)
                self.assertNotRegex(result.out, r"PASS|MISMATCH|expected")

    def test_short_version_reports_failure_without_a_version_value_or_more_commands(self):
        result = self.run_version(PresenceDevice(version_data=diagnostic.EXPECTED_VERSION[:5]))
        self.assertEqual(result.code, 1)
        self.assertEqual(result.commands, [(b"\xe4\x06\x50\x07\xf0\x00", 6)])
        self.assertIn("Short version response: 5/6 bytes", result.out)
        self.assertNotIn("Reported firmware version:", result.out)
        self.assertNotIn("Raw version bytes:", result.out)

    def test_failed_version_requests_sense_once_even_if_sense_also_fails(self):
        for sense_fails in (False, True):
            device = BotDevice(status=1) if sense_fails else PresenceDevice(version_status=1)
            with self.subTest(sense_fails=sense_fails):
                result = self.run_version(device)
                self.assertEqual(result.code, 1)
                self.assertEqual(result.commands, [(b"\xe4\x06\x50\x07\xf0\x00", 6),
                                                   (diagnostic.REQUEST_SENSE_CDB, 18)])
                self.assertNotIn("Reported firmware version:", result.out)
                self.assertNotIn("Raw version bytes:", result.out)


class PresenceOnlyTests(unittest.TestCase):
    def run_presence(self, device, *, verbose=False):
        output = io.StringIO()
        transport = diagnostic.BotTransport(device, 0x02, 0x81)
        with redirect_stdout(output):
            code = diagnostic.run_presence_check(transport, verbose=verbose)
        commands = [(packet[15:15 + packet[14]], struct.unpack_from("<I", packet, 8)[0])
                    for _, packet, _ in device.writes]
        return SimpleNamespace(code=code, out=output.getvalue(), commands=commands)

    def test_presence_spec_is_separate_from_normal_diagnostics_and_builds_a_read(self):
        self.assertEqual(diagnostic.PRESENCE_INPUT_SPEC.address, 0xC650)
        self.assertEqual(diagnostic.PRESENCE_INPUT_SPEC.length, 1)
        self.assertNotIn(diagnostic.PRESENCE_INPUT_SPEC, diagnostic.READ_SPECS)
        self.assertFalse(any(spec.address == 0xC650 for spec in diagnostic.READ_SPECS))
        self.assertEqual(diagnostic.build_e4_cdb(diagnostic.PRESENCE_INPUT_SPEC), b"\xe4\x01\x50\xc6\x50\x00")

    def test_only_version_and_candidate_register_are_read_and_bit_two_is_used(self):
        expected = [(b"\xe4\x06\x50\x07\xf0\x00", 6), (b"\xe4\x01\x50\xc6\x50\x00", 1)]
        for value, level, verbose in ((0xFB, "LOW", False), (0x04, "HIGH", False), (0x04, "HIGH", True)):
            with self.subTest(value=value, verbose=verbose):
                result = self.run_presence(PresenceDevice(value=value), verbose=verbose)
                self.assertEqual(result.code, 0, result.out)
                self.assertEqual(result.commands, expected)
                self.assertIn(f"C650 raw: 0x{value:02X}", result.out)
                self.assertIn(f"Candidate GPIO2 bit: {level}", result.out)
                self.assertIn("unconfirmed", result.out)
                pass_lines = [line for line in result.out.splitlines() if "PASS" in line]
                self.assertEqual(len(pass_lines), 1)
                self.assertIn("firmware version", pass_lines[0])

    def test_wrong_version_stops_before_reading_the_candidate(self):
        for version in ("24 01 29 85 00 00", "25 01 29 00 00 00", "26 01 29 00 00 01",
                        "27 01 29 00 00 01", "28 01 29 00 00 00"):
            with self.subTest(version=version):
                result = self.run_presence(PresenceDevice(version_data=bytes.fromhex(version)))
                self.assertEqual(result.code, 1)
                self.assertEqual(result.commands, [(b"\xe4\x06\x50\x07\xf0\x00", 6)])
                self.assertIn("mismatch", result.out)
                self.assertNotIn("C650 raw", result.out)
                self.assertNotRegex(result.out, r"\b(?:HIGH|LOW)\b")

    def test_known_hddpc_patch_allows_only_the_existing_presence_sequence(self):
        self.assertEqual(diagnostic.EXPECTED_VERSION, bytes.fromhex("24 01 29 00 00 00"))
        self.assertEqual(diagnostic.HDDPC_PATCH_VERSION, bytes.fromhex("26 01 29 00 00 00"))
        for verbose in (False, True):
            with self.subTest(verbose=verbose):
                result = self.run_presence(PresenceDevice(version_data=diagnostic.HDDPC_PATCH_VERSION), verbose=verbose)
                self.assertEqual(result.code, 0, result.out)
                self.assertEqual(result.commands, [(b"\xe4\x06\x50\x07\xf0\x00", 6),
                                                   (b"\xe4\x01\x50\xc6\x50\x00", 1)])
                self.assertIn("known experimental startup-HDDPC patch", result.out)
                self.assertIn("firmware version 260129_00_00_00", result.out)
                self.assertIn("C650 raw: 0x04", result.out)
                if verbose:
                    self.assertIn("does not prove the complete image hash", result.out)

    def test_known_initialization_patch_allows_only_the_existing_presence_sequence(self):
        self.assertEqual(diagnostic.INIT_PATCH_VERSION, bytes.fromhex("27 01 29 00 00 00"))
        result = self.run_presence(PresenceDevice(version_data=diagnostic.INIT_PATCH_VERSION))
        self.assertEqual(result.code, 0, result.out)
        self.assertEqual(result.commands, [(b"\xe4\x06\x50\x07\xf0\x00", 6),
                                           (b"\xe4\x01\x50\xc6\x50\x00", 1)])
        self.assertIn("known experimental vendor initialization patch", result.out)
        self.assertIn("firmware version 270129_00_00_00", result.out)
        self.assertIn("C650 raw: 0x04", result.out)

    def test_short_or_failed_version_cannot_be_used_to_interpret_presence(self):
        for settings in ({"version_data": diagnostic.EXPECTED_VERSION[:5]}, {"version_status": 1}):
            with self.subTest(settings=settings):
                result = self.run_presence(PresenceDevice(**settings))
                self.assertEqual(result.code, 1)
                e4 = [cdb for cdb, _ in result.commands if cdb[0] == 0xE4]
                self.assertEqual(e4, [b"\xe4\x06\x50\x07\xf0\x00"])
                self.assertTrue(all(cdb[0] in (0xE4, 0x03) for cdb, _ in result.commands))
                self.assertNotIn("C650 raw", result.out)
                self.assertNotRegex(result.out, r"\b(?:HIGH|LOW)\b")

    def test_short_or_failed_candidate_response_cannot_produce_a_level(self):
        for settings in ({"candidate_data": b""}, {"candidate_status": 1}):
            with self.subTest(settings=settings):
                result = self.run_presence(PresenceDevice(**settings))
                self.assertEqual(result.code, 1)
                e4 = [cdb for cdb, _ in result.commands if cdb[0] == 0xE4]
                self.assertEqual(e4, [b"\xe4\x06\x50\x07\xf0\x00", b"\xe4\x01\x50\xc6\x50\x00"])
                self.assertNotIn("C650 raw", result.out)
                self.assertNotRegex(result.out, r"\b(?:HIGH|LOW)\b")


class DarwinCaptureGuardTests(unittest.TestCase):
    def target_tree(self):
        return [{
            "IOObjectClass": "IOUSBHostDevice", "USB Address": 2,
            "idVendor": diagnostic.TARGET_VID, "idProduct": diagnostic.TARGET_PID,
            "IORegistryEntryChildren": [{
                "IOObjectClass": "IOUSBHostInterface",
                "idVendor": diagnostic.TARGET_VID, "idProduct": diagnostic.TARGET_PID,
                "IORegistryEntryChildren": [{
                    "IOObjectClass": "IOUSBMassStorageInterfaceNub",
                    "idVendor": diagnostic.TARGET_VID, "idProduct": diagnostic.TARGET_PID,
                    "IORegistryEntryChildren": [],
                }],
            }],
        }]

    def test_nested_interface_and_storage_nub_ids_do_not_create_false_ambiguity(self):
        diagnostic.validate_detach_registry(self.target_tree(), DiagnosticDevice())

    def test_media_or_bsd_descendant_prevents_capture(self):
        for descendant in (
            {"IOObjectClass": "IOMedia"},
            {"IOObjectClass": "AppleAPFSMedia"},
            {"IOObjectClass": "DiskObject", "BSD Name": "disk9"},
        ):
            tree = self.target_tree()
            tree[0]["IORegistryEntryChildren"][0]["IORegistryEntryChildren"][0]["IORegistryEntryChildren"].append(descendant)
            with self.subTest(descendant=descendant), self.assertRaises(diagnostic.SetupError):
                diagnostic.validate_detach_registry(tree, DiagnosticDevice())

    def test_multiple_physical_targets_or_mismatched_address_prevents_capture(self):
        duplicate = self.target_tree() + self.target_tree()
        wrong_address = self.target_tree()
        wrong_address[0]["USB Address"] = 99
        for tree in (duplicate, wrong_address, []):
            with self.subTest(tree=tree), self.assertRaises(diagnostic.SetupError):
                diagnostic.validate_detach_registry(tree, DiagnosticDevice())

    def test_missing_class_or_malformed_children_fail_closed(self):
        for descendant in ({"IORegistryEntryName": "unknown child"}, {"IOObjectClass": "Known", "IORegistryEntryChildren": "bad"}):
            tree = self.target_tree()
            tree[0]["IORegistryEntryChildren"].append(descendant)
            with self.subTest(descendant=descendant), self.assertRaises(diagnostic.SetupError):
                diagnostic.validate_detach_registry(tree, DiagnosticDevice())


class CommandLineTests(unittest.TestCase):
    def run_main(self, devices, args):
        output, errors = io.StringIO(), io.StringIO()
        with fake_usb_util() as utility:
            usb = sys.modules["usb"]
            core = ModuleType("usb.core")
            core.find = Mock(return_value=devices)
            usb.core = core
            library = ModuleType("libusb_package")
            library.get_libusb1_backend = Mock(return_value=object())
            with (
                patch.dict(sys.modules, {"usb.core": core, "libusb_package": library}),
                patch.object(diagnostic.sys, "platform", "linux"),
                redirect_stdout(output), redirect_stderr(errors),
            ):
                try:
                    code = diagnostic.main(args)
                except SystemExit as error:
                    code = error.code
            return SimpleNamespace(code=code, out=output.getvalue(), err=errors.getvalue(), utility=utility, find=core.find)

    def test_list_never_claims_detaches_or_sends_a_bulk_command(self):
        device = DiagnosticDevice()
        result = self.run_main([device], ["--list"])
        self.assertEqual(result.code, 0, result.err)
        result.utility.claim_interface.assert_not_called()
        self.assertEqual(device.configuration_reads, 0)
        self.assertEqual(device.writes, [])
        self.assertEqual(device.detached, [])

    def test_default_cli_uses_existing_configuration_without_detach_and_releases(self):
        device = DiagnosticDevice()
        result = self.run_main([device], [])
        self.assertEqual(result.code, 0, result.err)
        self.assertEqual(device.configuration_reads, 1)
        self.assertEqual(device.control_reads, [(0x81, 0x0A, 0, 0, 1, 2000)])
        self.assertEqual(device.detached, [])
        result.utility.claim_interface.assert_called_once_with(device, 0)
        result.utility.release_interface.assert_called_once_with(device, 0)
        result.utility.dispose_resources.assert_called_once_with(device)

    def test_cli_refuses_an_active_uas_or_unknown_alternate_before_bot(self):
        for alternate in (b"\x01", b"", b"\x00\x00"):
            device = DiagnosticDevice()
            device.alternate = alternate
            with self.subTest(alternate=alternate):
                result = self.run_main([device], [])
                self.assertEqual(result.code, 2, result.err)
                self.assertEqual(device.writes, [])
                result.utility.release_interface.assert_called_once_with(device, 0)
                result.utility.dispose_resources.assert_called_once_with(device)

    def test_print_python_exits_before_usb_dependencies_or_enumeration(self):
        output = io.StringIO()
        with patch.dict(sys.modules, {"usb": None, "libusb_package": None}), redirect_stdout(output):
            code = diagnostic.main(["--print-python"])
        self.assertEqual(code, 0)
        self.assertEqual(output.getvalue().strip(), sys.executable)

    def test_presence_only_cli_sends_no_normal_diagnostics_or_wake_commands(self):
        device = PresenceDevice(value=0xFB)
        result = self.run_main([device], ["--presence-only"])
        self.assertEqual(result.code, 0, result.err)
        commands = [packet[15:15 + packet[14]] for _, packet, _ in device.writes]
        self.assertEqual(commands, [b"\xe4\x06\x50\x07\xf0\x00", b"\xe4\x01\x50\xc6\x50\x00"])
        self.assertEqual(device.control_reads, [(0x81, 0x0A, 0, 0, 1, 2000)])
        result.utility.release_interface.assert_called_once_with(device, 0)
        self.assertIn("Candidate GPIO2 bit: LOW", result.out)

    def test_version_only_cli_sends_one_fixed_read_and_releases_the_interface(self):
        device = PresenceDevice(version_data=bytes.fromhex("25 01 29 00 00 00"))
        result = self.run_main([device], ["--version-only"])
        self.assertEqual(result.code, 0, result.err)
        commands = [packet[15:15 + packet[14]] for _, packet, _ in device.writes]
        self.assertEqual(commands, [b"\xe4\x06\x50\x07\xf0\x00"])
        self.assertEqual(device.control_reads, [(0x81, 0x0A, 0, 0, 1, 2000)])
        self.assertEqual(device.detached, [])
        result.utility.claim_interface.assert_called_once_with(device, 0)
        result.utility.release_interface.assert_called_once_with(device, 0)
        result.utility.dispose_resources.assert_called_once_with(device)
        self.assertIn("250129_00_00_00", result.out)
        self.assertIn("25 01 29 00 00 00", result.out)
        self.assertNotIn("PASS", result.out)

    def test_version_only_conflicts_are_refused_before_usb_enumeration(self):
        for extra in ("--list", "--presence-only", "--probe-media"):
            device = PresenceDevice()
            with self.subTest(extra=extra):
                result = self.run_main([device], ["--version-only", extra])
                self.assertEqual(result.code, 2)
                result.find.assert_not_called()
                result.utility.claim_interface.assert_not_called()
                self.assertEqual(device.writes, [])

    def test_version_only_print_python_still_needs_no_usb_import(self):
        output = io.StringIO()
        with patch.dict(sys.modules, {"usb": None, "libusb_package": None}), redirect_stdout(output):
            code = diagnostic.main(["--version-only", "--print-python"])
        self.assertEqual(code, 0)
        self.assertEqual(output.getvalue().strip(), sys.executable)

    def test_version_only_transport_failure_reports_no_value_and_releases(self):
        device = PresenceDevice()
        device.signature = b"FAIL"
        result = self.run_main([device], ["--version-only"])
        self.assertEqual(result.code, 2, result.err)
        self.assertEqual(len(device.writes), 1)
        self.assertIn("Invalid CSW signature", result.err)
        self.assertNotIn("Reported firmware version:", result.out)
        self.assertNotIn("Raw version bytes:", result.out)
        result.utility.release_interface.assert_called_once_with(device, 0)
        result.utility.dispose_resources.assert_called_once_with(device)

    def test_presence_only_conflicts_are_refused_before_usb_enumeration(self):
        for extra in ("--list", "--probe-media"):
            device = PresenceDevice()
            with self.subTest(extra=extra):
                result = self.run_main([device], ["--presence-only", extra])
                self.assertEqual(result.code, 2)
                result.find.assert_not_called()
                result.utility.claim_interface.assert_not_called()
                self.assertEqual(device.writes, [])

    def test_presence_only_print_python_still_needs_no_usb_import(self):
        output = io.StringIO()
        with patch.dict(sys.modules, {"usb": None, "libusb_package": None}), redirect_stdout(output):
            code = diagnostic.main(["--presence-only", "--print-python"])
        self.assertEqual(code, 0)
        self.assertEqual(output.getvalue().strip(), sys.executable)

    def test_ambiguous_cli_targets_are_refused_before_claim_or_bulk_io(self):
        first, second = DiagnosticDevice(), DiagnosticDevice()
        second.bus, second.address = 3, 4
        result = self.run_main([first, second], [])
        self.assertEqual(result.code, 2, result.err)
        result.utility.claim_interface.assert_not_called()
        self.assertEqual(first.writes + second.writes, [])

    def test_transport_failure_still_releases_the_claimed_interface(self):
        device = DiagnosticDevice()
        device.signature = b"FAIL"
        result = self.run_main([device], [])
        self.assertEqual(result.code, 2, result.err)
        self.assertEqual(len(device.writes), 1)
        result.utility.release_interface.assert_called_once_with(device, 0)
        result.utility.dispose_resources.assert_called_once_with(device)
        self.assertEqual(device.detached, [])


if __name__ == "__main__":
    unittest.main()
