#!/usr/bin/env python3
# /// script
# requires-python = ">=3.12"
# dependencies = ["pyusb==1.3.1", "libusb-package==1.0.30.1"]
# ///
"""Read fixed ASM2464PDX diagnostics over USB bulk-only transport.

No flash-program or register-write CDBs are sent. The firmware's E4 handler
can change runtime timer controls; explicit macOS capture can re-enumerate.
No reset/configuration-change API or automatic recovery is used.
Importing this module does not enumerate or open USB devices.
"""

from __future__ import annotations

import argparse
from contextlib import contextmanager
from dataclasses import dataclass
import struct
import sys


TARGET_VID = 0x174C
TARGET_PID = 0x2461
EXPECTED_VERSION = bytes.fromhex("24 01 29 00 00 00")
HDDPC_PATCH_VERSION = bytes.fromhex("26 01 29 00 00 00")
INIT_PATCH_VERSION = bytes.fromhex("27 01 29 00 00 00")
INQUIRY_CDB = bytes.fromhex("12 00 00 00 24 00")
REQUEST_SENSE_CDB = bytes.fromhex("03 00 00 00 12 00")
TEST_UNIT_READY_CDB = bytes(6)
READ_CAPACITY_10_CDB = bytes.fromhex("25 00 00 00 00 00 00 00 00 00")
CBW_SIGNATURE = b"USBC"
CSW_SIGNATURE = b"USBS"


class SetupError(RuntimeError):
    """The selected device or interface cannot be used as requested."""


class TransportError(RuntimeError):
    """A transfer failed or BOT framing no longer has a known state."""


@dataclass(frozen=True)
class ReadSpec:
    name: str
    address: int
    length: int


READ_SPECS = (
    ReadSpec("firmware_version", 0x07F0, 6),
    ReadSpec("hddpc_control", 0xC656, 1),
    ReadSpec("state_0a89", 0x0A89, 1),
    ReadSpec("state_0a2a", 0x0A2A, 1),
    ReadSpec("state_0b27_0b2d", 0x0B27, 7),
    ReadSpec("state_0b62", 0x0B62, 1),
    ReadSpec("state_b480", 0xB480, 1),
    ReadSpec("state_0b3b", 0x0B3B, 1),
    ReadSpec("state_0b8c", 0x0B8C, 1),
    ReadSpec("state_0864_0867", 0x0864, 4),
    ReadSpec("state_0872", 0x0872, 1),
    ReadSpec("state_0894", 0x0894, 1),
    ReadSpec("state_08b6", 0x08B6, 1),
    ReadSpec("state_08d8", 0x08D8, 1),
    ReadSpec("state_05ce", 0x05CE, 1),
    ReadSpec("state_05b5", 0x05B5, 1),
    ReadSpec("state_0006", 0x0006, 1),
)
PRESENCE_INPUT_SPEC = ReadSpec("presence_input_candidate", 0xC650, 1)
INITIALIZATION_READ_SPECS = (
    ReadSpec("firmware_version", 0x07F0, 6),
    ReadSpec("hddpc_control", 0xC656, 1),
    ReadSpec("runtime_flags_mode", 0x0A29, 2),
    ReadSpec("state_0a89", 0x0A89, 1),
    ReadSpec("dispatch_state", 0x0A8A, 1),
    ReadSpec("state_0b27_0b2d", 0x0B27, 7),
    ReadSpec("state_0b2e", 0x0B2E, 1),
    ReadSpec("state_0b30_0b32", 0x0B30, 3),
    ReadSpec("periodic_event", 0x0B3D, 1),
    ReadSpec("state_0b62", 0x0B62, 1),
    ReadSpec("recovery_state", 0x0B8A, 4),
    ReadSpec("enable_timer", 0xCC5D, 1),
    ReadSpec("recovery_timer", 0xCC1D, 1),
    ReadSpec("state_0872", 0x0872, 1),
    ReadSpec("discovered_count", 0x09A3, 1),
    ReadSpec("saved_handshake", 0x09A7, 1),
    ReadSpec("state_05b5", 0x05B5, 1),
    ReadSpec("controller_status", 0xB432, 1),
    ReadSpec("controller_ready", 0xE765, 1),
    ReadSpec("boot_status", 0xE795, 1),
)
USB4_ENTRY_READ_SPECS = (
    ReadSpec("firmware_version", 0x07F0, 6),
    ReadSpec("runtime_flags_mode", 0x0A29, 2),
    ReadSpec("pd_entry_policy", 0x0AE8, 1),
    ReadSpec("pd_revision", 0x0AF6, 1),
    ReadSpec("pd_parser_scratch", 0x0AD6, 1),
)
PD_BUFFER_META_SPECS = (
    ReadSpec("pd_hardware_mode", 0xE400, 1),
    ReadSpec("pd_slot_count", 0x0B01, 1),
    ReadSpec("pd_consumer", 0x0AED, 1),
)
PD_RX_SLOT_SPECS = tuple(
    ReadSpec(f"pd_rx_slot_{index}", 0xE440 + 0x20 * index, 6)
    for index in range(16)
)
PD_TX_BUFFER_SPEC = ReadSpec("pd_tx_identity_buffer", 0xE420, 22)


def build_e4_cdb(spec: ReadSpec) -> bytes:
    """Build only one of the fixed, reviewed PDX XDATA-read requests."""
    if (spec not in READ_SPECS and spec != PRESENCE_INPUT_SPEC
            and spec not in INITIALIZATION_READ_SPECS
            and spec not in USB4_ENTRY_READ_SPECS
            and spec not in PD_BUFFER_META_SPECS
            and spec not in PD_RX_SLOT_SPECS and spec != PD_TX_BUFFER_SPEC):
        raise ValueError("The register read is not in the fixed diagnostic allowlist.")
    return bytes((0xE4, spec.length, 0x50, spec.address >> 8, spec.address & 0xFF, 0))


def build_e0_cdb(index: int) -> bytes:
    """Read one of the two primary 128-byte flash configuration tables."""
    if type(index) is not int or index not in (0, 1):
        raise ValueError("Only primary configuration table 0 or 1 is permitted.")
    return bytes((0xE0, 0x50, index, 0, 0, 0))


def validate_config_table(data: bytes) -> dict:
    if len(data) != 128:
        raise ValueError("A configuration table must contain exactly 128 bytes.")
    marker_valid = data[126] == 0x5A
    calculated_checksum = sum(data[4:127]) & 0xFF
    checksum_valid = data[127] == calculated_checksum
    return {"valid": marker_valid and checksum_valid,
            "marker_valid": marker_valid, "checksum_valid": checksum_valid,
            "stored_checksum": data[127], "calculated_checksum": calculated_checksum}


@dataclass(frozen=True)
class BotResult:
    cdb: bytes
    data: bytes
    status: int
    residue: int
    tag: int


def hex_bytes(data: bytes) -> str:
    return data.hex(" ").upper() or "(empty)"


def format_firmware_version(data: bytes) -> str:
    if len(data) != 6:
        raise ValueError("A firmware version must contain exactly six bytes.")
    return data[:3].hex().upper() + "_" + "_".join(f"{value:02X}" for value in data[3:])


def known_firmware_version(data: bytes) -> str | None:
    if data == EXPECTED_VERSION:
        return f"expected firmware version {format_firmware_version(data)}"
    if data == HDDPC_PATCH_VERSION:
        return f"known experimental startup-HDDPC patch, firmware version {format_firmware_version(data)}"
    if data == INIT_PATCH_VERSION:
        return f"known experimental vendor initialization patch, firmware version {format_firmware_version(data)}"
    return None


class BotTransport:
    """Synchronous BOT read/no-data transactions on a duck-typed PyUSB device.

    A valid command failure (CSW status 1) is returned for sense retrieval.
    Transport failures stop the session; this class never retries or resets it.
    The command-line entry point supplies only fixed read commands.
    """

    def __init__(self, device, out_endpoint: int, in_endpoint: int,
                 timeout_ms: int = 2000, trace=None):
        if not 1 <= timeout_ms <= 60000:
            raise ValueError("Use a timeout of 1 through 60000 milliseconds.")
        if out_endpoint & 0x80 or not in_endpoint & 0x80:
            raise ValueError("BOT requires a bulk OUT endpoint and a bulk IN endpoint.")
        self.device = device
        self.out_endpoint = out_endpoint
        self.in_endpoint = in_endpoint
        self.timeout_ms = timeout_ms
        self.trace = trace
        self.desynchronized = False
        self._next_tag = 1

    def _log(self, message: str) -> None:
        if self.trace is not None:
            self.trace(message)

    def _fail(self, message: str):
        self.desynchronized = True
        raise TransportError(message)

    def read(self, cdb: bytes, allocation_length: int) -> BotResult:
        if self.desynchronized:
            raise TransportError("BOT session stopped after an earlier transport error; no further commands were sent.")
        cdb = bytes(cdb)
        if len(cdb) not in (6, 10, 12, 16):
            raise ValueError("CDB length must be 6, 10, 12, or 16 bytes.")
        if not 0 <= allocation_length <= 255:
            raise ValueError("This diagnostic transport accepts 0 through 255 data-IN bytes.")
        tag = self._next_tag
        self._next_tag = (tag + 1) & 0xFFFFFFFF or 1
        cbw = struct.pack("<4sIIBBB16s", CBW_SIGNATURE, tag, allocation_length,
                          0x80, 0, len(cdb), cdb.ljust(16, b"\x00"))
        self._log(f"TX CDB: {hex_bytes(cdb)} | tag={tag} | data-IN={allocation_length}")
        self._log(f"TX CBW: {hex_bytes(cbw)}")
        try:
            written = self.device.write(self.out_endpoint, cbw, timeout=self.timeout_ms)
        except Exception as error:
            self._fail(f"CBW transfer failed: {error}. No retry or reset was attempted.")
        if written != len(cbw):
            self._fail(f"Short CBW write: {written}/31 bytes. No further commands were sent.")
        data = b""
        if allocation_length:
            try:
                data = bytes(self.device.read(self.in_endpoint, allocation_length,
                                              timeout=self.timeout_ms))
            except Exception as error:
                self._fail(f"Data-IN transfer failed: {error}. No retry, halt clear, or reset was attempted.")
        self._log(f"RX data: {hex_bytes(data)} | {len(data)}/{allocation_length} bytes")
        if len(data) > allocation_length:
            self._fail("Data-IN exceeded the requested length.")
        try:
            csw = bytes(self.device.read(self.in_endpoint, 13, timeout=self.timeout_ms))
        except Exception as error:
            self._fail(f"CSW transfer failed: {error}. No retry or reset was attempted.")
        self._log(f"RX CSW: {hex_bytes(csw)}")
        if len(csw) != 13:
            self._fail(f"Invalid CSW length: {len(csw)}, expected 13.")
        signature, returned_tag, residue, status = struct.unpack("<4sIIB", csw)
        self._log(f"CSW tag={returned_tag} residue={residue} status={status}")
        if signature != CSW_SIGNATURE:
            self._fail("Invalid CSW signature; expected USBS.")
        if returned_tag != tag:
            self._fail(f"CSW tag mismatch: {returned_tag}, expected {tag}.")
        if residue > allocation_length:
            self._fail(f"CSW residue {residue} exceeds the requested {allocation_length} bytes.")
        if status not in (0, 1, 2):
            self._fail(f"Reserved CSW status {status}.")
        if status == 2:
            self._fail("CSW reports a BOT phase error. The session is stopped without recovery.")
        if len(data) + residue != allocation_length:
            self._fail(f"Data/residue mismatch: received {len(data)}, residue {residue}, requested {allocation_length}.")
        return BotResult(cdb=cdb, data=data, status=status, residue=residue, tag=tag)


def select_device(devices, bus: int | None = None, address: int | None = None):
    targets = [device for device in devices
               if device.idVendor == TARGET_VID and device.idProduct == TARGET_PID
               and (bus is None or device.bus == bus)
               and (address is None or device.address == address)]
    if not targets:
        raise SetupError("No matching 174c:2461 device was found at the requested bus/address.")
    if len(targets) != 1:
        raise SetupError("Multiple 174c:2461 devices match. Use --list, then select --bus and --address.")
    return targets[0]


def validate_interface(configuration):
    """Return active-config interface 0/alt 0 and its two bulk endpoints."""
    try:
        interface = configuration[(0, 0)]
    except (KeyError, IndexError) as error:
        raise SetupError("Active configuration has no interface 0, alternate setting 0.") from error
    if (interface.bInterfaceNumber, interface.bAlternateSetting,
            interface.bInterfaceClass, interface.bInterfaceSubClass,
            interface.bInterfaceProtocol) != (0, 0, 8, 6, 0x50):
        raise SetupError("Interface 0/alt 0 must be mass-storage class 8/subclass 6/BOT protocol 0x50.")
    endpoints = list(interface)
    if len(endpoints) != 2 or any(endpoint.bmAttributes & 3 != 2 for endpoint in endpoints):
        raise SetupError("The selected interface must have exactly two bulk endpoints.")
    inputs = [endpoint.bEndpointAddress for endpoint in endpoints if endpoint.bEndpointAddress & 0x80]
    outputs = [endpoint.bEndpointAddress for endpoint in endpoints if not endpoint.bEndpointAddress & 0x80]
    if len(inputs) != 1 or len(outputs) != 1 or not (inputs[0] & 0x0F) or not (outputs[0] & 0x0F):
        raise SetupError("The selected interface must have one nonzero bulk IN and one bulk OUT endpoint.")
    return interface, outputs[0], inputs[0]


def verify_alternate_zero(device, timeout_ms: int = 2000) -> None:
    """Read GET_INTERFACE after claiming; never change the alternate setting."""
    alternate = bytes(device.ctrl_transfer(0x81, 0x0A, 0, 0, 1, timeout=timeout_ms))
    if alternate != b"\x00":
        raise SetupError(f"GET_INTERFACE did not confirm active alternate setting 0: {hex_bytes(alternate)}. No BOT commands were sent.")


def _registry_entries(tree):
    roots = tree if isinstance(tree, list) else [tree]
    for node in roots:
        if not isinstance(node, dict):
            raise SetupError("USB registry output contains a malformed entry.")
        yield node
        children = node.get("IORegistryEntryChildren", [])
        if not isinstance(children, list):
            raise SetupError("USB registry output has malformed child entries.")
        yield from _registry_entries(children)


def validate_detach_registry(tree, device) -> None:
    """Reject ambiguous registry identity or any media under the selected target."""
    targets = [node for node in _registry_entries(tree)
               if node.get("IOObjectClass") == "IOUSBHostDevice"
               and node.get("idVendor") == TARGET_VID and node.get("idProduct") == TARGET_PID]
    if len(targets) != 1:
        raise SetupError("macOS capture requires exactly one 174c:2461 registry target; identity is ambiguous or absent.")
    target = targets[0]
    if type(target.get("USB Address")) is not int or target["USB Address"] != device.address:
        raise SetupError("macOS registry USB address does not establish the selected target's identity; capture refused.")
    if target.get("IOObjectClass") != "IOUSBHostDevice":
        raise SetupError("macOS registry target is not an identified IOUSBHostDevice; capture refused.")
    # Global uniqueness plus USB Address avoids assuming a libusb bus/locationID mapping.
    for node in _registry_entries(target):
        node_class = node.get("IOObjectClass")
        if not isinstance(node_class, str):
            raise SetupError("A registry descendant has no class metadata; absence of media cannot be established.")
        if node_class.endswith("Media") or "BSD Name" in node:
            raise SetupError("The target has an IOMedia/media or BSD disk descendant. Capture is refused; no automatic unmount is performed.")


def guard_darwin_detach(device, runner=None) -> None:
    """User-invoked pre-capture registry check; does not run at import time."""
    if sys.platform != "darwin":
        return
    import plistlib
    import subprocess

    if runner is None:
        runner = subprocess.run
    try:
        completed = runner(["/usr/sbin/ioreg", "-a", "-r", "-c", "IOUSBHostDevice", "-l", "-w", "0"],
                           capture_output=True, check=True, timeout=10)
        tree = plistlib.loads(completed.stdout)
    except Exception as error:
        raise SetupError(f"Could not verify the macOS target has no media before capture: {error}") from error
    validate_detach_registry(tree, device)


@contextmanager
def claim_interface(device, interface_number: int = 0, detach_kernel_driver: bool = False,
                    usb_util=None):
    """Claim once; always release resources; detach only with explicit opt-in."""
    if interface_number != 0:
        raise SetupError("Only interface 0 is permitted.")
    if usb_util is None:
        import usb.util as usb_util
    claimed = False
    detached = False
    body_error = None
    try:
        if detach_kernel_driver:
            print("Explicit kernel-driver detach requested. On macOS, capture may require sudo and may briefly disconnect/re-enumerate the device. No automatic retry will occur.", file=sys.stderr, flush=True)
            try:
                active = device.is_kernel_driver_active(interface_number)
            except NotImplementedError as error:
                raise SetupError("This USB backend cannot determine kernel-driver ownership; no detach was attempted.") from error
            if active:
                device.detach_kernel_driver(interface_number)
                detached = True
        usb_util.claim_interface(device, interface_number)
        claimed = True
        yield device
    except BaseException as error:
        body_error = error
        raise
    finally:
        cleanup_errors = []
        if claimed:
            try:
                usb_util.release_interface(device, interface_number)
            except Exception as error:
                cleanup_errors.append(f"release interface: {error}")
        if detached:
            try:
                device.attach_kernel_driver(interface_number)
            except Exception as error:
                cleanup_errors.append(f"reattach kernel driver: {error}")
        try:
            usb_util.dispose_resources(device)
        except Exception as error:
            cleanup_errors.append(f"dispose USB resources: {error}")
        if cleanup_errors:
            message = "USB cleanup: " + "; ".join(cleanup_errors)
            if body_error is None:
                raise SetupError(message)
            print(message, file=sys.stderr, flush=True)


def print_sense(data: bytes) -> None:
    if not data:
        print("  Sense data is empty.", flush=True)
        return
    response = data[0] & 0x7F
    if response in (0x70, 0x71) and len(data) >= 14:
        key, asc, ascq = data[2] & 0x0F, data[12], data[13]
    elif response in (0x72, 0x73) and len(data) >= 4:
        key, asc, ascq = data[1] & 0x0F, data[2], data[3]
    else:
        print("  Sense response is short or has an unrecognized format.", flush=True)
        return
    print(f"  Sense key=0x{key:X} ASC=0x{asc:02X} ASCQ=0x{ascq:02X}", flush=True)
    if (key, asc, ascq) == (0x02, 0x3A, 0x00):
        print("  NOT READY: medium not present. The bridge reports no usable storage medium.", flush=True)


def request_sense_once(transport: BotTransport) -> None:
    print("  Command failed (valid CSW). Requesting sense once.", flush=True)
    sense = transport.read(REQUEST_SENSE_CDB, 18)
    if sense.status == 0:
        print_sense(sense.data)
    else:
        print("  REQUEST SENSE also failed; no recursive sense request was sent.", flush=True)


def run_media_probe(transport: BotTransport) -> int:
    """One normal readiness check, capacity if ready, and a control reread."""
    failures = 0
    hddpc_spec = next(spec for spec in READ_SPECS if spec.name == "hddpc_control")

    def control(label):
        print(f"\n{label}", flush=True)
        result = transport.read(build_e4_cdb(hddpc_spec), 1)
        if result.status == 1:
            request_sense_once(transport)
            return False
        if len(result.data) != 1:
            print("  Short control response; no value is inferred.", flush=True)
            return False
        print(f"  C656=0x{result.data[0]:02X}; bit 5 is {'SET' if result.data[0] & 0x20 else 'CLEAR'}.", flush=True)
        return True

    if not control("probe_media_control_before"):
        failures += 1
    print("\nprobe_media_test_unit_ready", flush=True)
    print("  Sending one normal readiness command. Firmware may wake the downstream device; no readiness retry is performed.", flush=True)
    ready = transport.read(TEST_UNIT_READY_CDB, 0)
    if ready.status == 1:
        failures += 1
        request_sense_once(transport)
    else:
        print("  TEST UNIT READY passed. Reading capacity once.", flush=True)
        capacity = transport.read(READ_CAPACITY_10_CDB, 8)
        if capacity.status == 1:
            failures += 1
            request_sense_once(transport)
        elif len(capacity.data) != 8:
            failures += 1
            print("  Short capacity response; no capacity is inferred.", flush=True)
        else:
            last_lba, block_bytes = struct.unpack(">II", capacity.data)
            if block_bytes == 0:
                failures += 1
                print("  Capacity response has a zero block size; no capacity is inferred.", flush=True)
            elif last_lba == 0xFFFFFFFF:
                print(f"  READ CAPACITY(10) limit reached; block size={block_bytes}. READ CAPACITY(16) was not sent.", flush=True)
            else:
                print(f"  Capacity={(last_lba + 1) * block_bytes} bytes; {last_lba + 1} blocks of {block_bytes} bytes.", flush=True)
    # A valid not-ready CSW preserves BOT synchronization, so this still runs.
    if not control("probe_media_control_after"):
        failures += 1
    return 1 if failures else 0


def run_version_check(transport: BotTransport) -> int:
    """Read and report the six version bytes without an expected-image gate."""
    spec = next(spec for spec in READ_SPECS if spec.name == "firmware_version")
    print("\nFirmware version", flush=True)
    result = transport.read(build_e4_cdb(spec), spec.length)
    if result.status == 1:
        request_sense_once(transport)
        return 1
    if len(result.data) != spec.length:
        print(f"  Short version response: {len(result.data)}/{spec.length} bytes; no version is inferred.", flush=True)
        return 1
    reported = format_firmware_version(result.data)
    print(f"  Reported firmware version: {reported}", flush=True)
    print(f"  Raw version bytes: {hex_bytes(result.data)}", flush=True)
    return 0


def run_presence_check(transport: BotTransport, verbose: bool = False) -> int:
    """Read the version and one candidate GPIO input for a cold-boot comparison.

    The PDX firmware reads C650, but GPIO2=C650.2 comes from the PD map.
    A returned bit is not labelled card-present or card-absent here.
    """
    version_spec = next(spec for spec in READ_SPECS if spec.name == "firmware_version")
    print("\nFirmware version", flush=True)
    version = transport.read(build_e4_cdb(version_spec), version_spec.length)
    if version.status == 1:
        request_sense_once(transport)
        return 1
    if len(version.data) != version_spec.length:
        print("  Short version response. The presence-input read was not sent.", flush=True)
        return 1
    known_version = known_firmware_version(version.data)
    if known_version is None:
        print(f"  Version mismatch: {hex_bytes(version.data)}. Known versions are 240129_00_00_00, 260129_00_00_00, and 270129_00_00_00.", flush=True)
        print("  The presence-input read was not sent.", flush=True)
        return 1
    print(f"  PASS: Controller reports {known_version}.", flush=True)
    if verbose:
        print("  Detail: The reported version marker does not prove the complete image hash.", flush=True)

    print("\nPresence input (candidate GPIO2 mapping)", flush=True)
    result = transport.read(build_e4_cdb(PRESENCE_INPUT_SPEC), PRESENCE_INPUT_SPEC.length)
    if result.status == 1:
        request_sense_once(transport)
        return 1
    if len(result.data) != PRESENCE_INPUT_SPEC.length:
        print("  Short input response. No level is inferred.", flush=True)
        return 1
    value = result.data[0]
    print(f"  C650 raw: 0x{value:02X}", flush=True)
    print(f"  Candidate GPIO2 bit: {'HIGH' if value & 0x04 else 'LOW'} (mask 0x04)", flush=True)
    print("  Compare the card-removed and card-inserted readings. The GPIO2 mapping remains unconfirmed on PDX.", flush=True)
    if verbose:
        print("  This mode reads the version and C650 only. It sends no readiness request or GPIO configuration command.", flush=True)
    return 0


def run_initialization_check(transport: BotTransport, verbose: bool = False) -> int:
    """Read fixed initialization inputs, gated by the exact known version.

    Evidence: adt-re/src/discovery_status_evidence.json. These XDATA bytes
    expose firmware conditions, not measurements of PCIe clock/reset or link.
    """
    print("\nFirmware version", flush=True)
    version_spec = INITIALIZATION_READ_SPECS[0]
    version = transport.read(build_e4_cdb(version_spec), version_spec.length)
    if version.status == 1:
        request_sense_once(transport)
        return 1
    if len(version.data) != version_spec.length:
        print("  Short version response. Initialization reads were not sent.", flush=True)
        return 1
    known_version = known_firmware_version(version.data)
    if known_version is None:
        print(f"  Version mismatch: {hex_bytes(version.data)}. Initialization reads were not sent.", flush=True)
        return 1
    print(f"  Controller reports {known_version}.", flush=True)
    labels = {
        "hddpc_control": "HDDPC output latch",
        "runtime_flags_mode": "Runtime flags / configuration mode",
        "state_0a89": "Enable phase",
        "dispatch_state": "Recovery dispatch flag",
        "state_0b27_0b2d": "Enable request and option bytes",
        "state_0b2e": "Main-loop housekeeping gate",
        "state_0b30_0b32": "Configuration fields",
        "periodic_event": "Periodic-event flag",
        "state_0b62": "Enumeration inhibit",
        "recovery_state": "Recovery ticks / active / request / retries",
        "enable_timer": "Enable-timer control",
        "recovery_timer": "Recovery-timer control",
        "state_0872": "Port 0 phase",
        "discovered_count": "Firmware discovered count",
        "saved_handshake": "Saved command-handshake byte",
        "state_05b5": "Firmware ready count",
        "controller_status": "Controller status",
        "controller_ready": "Controller readiness bits",
        "boot_status": "Boot status",
    }
    print("\nInitialization snapshot (sequential reads, not an atomic snapshot)", flush=True)
    values = {}
    failures = 0
    for spec in INITIALIZATION_READ_SPECS[1:]:
        result = transport.read(build_e4_cdb(spec), spec.length)
        label = f"{labels[spec.name]} [0x{spec.address:04X}]"
        if result.status == 1:
            failures += 1
            print(f"  {label}: command failed; no value inferred.", flush=True)
            request_sense_once(transport)
        elif len(result.data) != spec.length:
            failures += 1
            print(f"  {label}: short response {len(result.data)}/{spec.length}; no value inferred.", flush=True)
        else:
            values[spec.name] = result.data
            print(f"  {label}: {hex_bytes(result.data)}", flush=True)

    print("\nFirmware conditions from the sampled values", flush=True)
    options = values.get("state_0b27_0b2d")
    mode = values.get("runtime_flags_mode")
    if options is not None and mode is not None:
        initialization_patch = version.data == INIT_PATCH_VERSION
        eligible = options[0] != 0 and mode[1] == 4 and (initialization_patch or options[6] == 0)
        requirements = ("requires 0B27!=0, 0A2A=4; version 27 bypasses the 0B2D check"
                        if initialization_patch else "requires 0B27!=0, 0B2D=0, 0A2A=4")
        print(f"  Initial timer-path inputs: {'ELIGIBLE' if eligible else 'NOT ELIGIBLE'} "
              f"({requirements}).", flush=True)
        print("  Input eligibility does not establish that the timer path ran.", flush=True)
    else:
        print("  Initial timer-path inputs: unavailable because a required read failed.", flush=True)

    inhibit = values.get("state_0b62")
    status = values.get("controller_status")
    ready = values.get("controller_ready")
    if status is not None:
        print(f"  (B432 & 07) == 07: {'YES' if (status[0] & 7) == 7 else 'NO'}.", flush=True)
    if ready is not None:
        print(f"  E765 bit 1 set: {'YES' if ready[0] & 2 else 'NO'}.", flush=True)
    if inhibit is not None and inhibit[0] != 0:
        print("  Controller-available predicate at CPU E255: FALSE (0B62 is nonzero).", flush=True)
    elif inhibit is not None and status is not None and ready is not None:
        available = (status[0] & 7) == 7 and bool(ready[0] & 2)
        print(f"  Controller-available predicate at CPU E255: {'TRUE' if available else 'FALSE'}.", flush=True)
    else:
        print("  Controller-available predicate at CPU E255: unavailable because a required read failed.", flush=True)
    print("  These conditions do not prove a trained PCIe link or show which routines ran earlier.", flush=True)
    print("  The saved 09A7 value alone does not establish command completion.", flush=True)
    if verbose:
        print("  Fixed XDATA reads only; no configuration-table read or readiness request was sent.", flush=True)
        print("  Observer effect: E4 handling clears bit 1 of CC38 and CC3A; its command result overwrites IDATA 0x6A with 1.", flush=True)
        print("  The reported version marker does not prove the complete image hash.", flush=True)
    return 1 if failures else 0


def run_usb4_entry_check(transport: BotTransport, verbose: bool = False) -> int:
    """Read current PD policy inputs; do not infer a transmitted identity.

    Evidence: adt-re/src/usb4_entry_evidence.json. The reviewed normal
    Identity path checks AE8, and its constructor for revision code 2 uses A29.
    AD6 is shared parser scratch, not a persistent negotiated-mode record.
    """
    print("\nFirmware version", flush=True)
    version_spec = USB4_ENTRY_READ_SPECS[0]
    version = transport.read(build_e4_cdb(version_spec), version_spec.length)
    if version.status == 1:
        request_sense_once(transport)
        return 1
    if len(version.data) != version_spec.length:
        print("  Short version response. USB4-entry reads were not sent.", flush=True)
        return 1
    known_version = known_firmware_version(version.data)
    if known_version is None:
        print(f"  Version mismatch: {hex_bytes(version.data)}. USB4-entry reads were not sent.", flush=True)
        return 1
    print(f"  Controller reports {known_version}.", flush=True)

    labels = {
        "runtime_flags_mode": "Runtime flags / configuration mode",
        "pd_entry_policy": "PD special-policy selector",
        "pd_revision": "PD header revision code",
        "pd_parser_scratch": "Shared PD parser byte",
    }
    values = {}
    failures = 0
    print("\nUSB4-entry inputs (sequential reads, not an atomic snapshot)", flush=True)
    for spec in USB4_ENTRY_READ_SPECS[1:]:
        result = transport.read(build_e4_cdb(spec), spec.length)
        label = f"{labels[spec.name]} [0x{spec.address:04X}]"
        if result.status == 1:
            failures += 1
            print(f"  {label}: command failed; no value inferred.", flush=True)
            request_sense_once(transport)
        elif len(result.data) != spec.length:
            failures += 1
            print(f"  {label}: short response {len(result.data)}/{spec.length}; no value inferred.", flush=True)
        else:
            values[spec.name] = result.data
            print(f"  {label}: {hex_bytes(result.data)}", flush=True)

    print("\nIdentity-response policy from the sampled inputs", flush=True)
    mode = values.get("runtime_flags_mode")
    policy = values.get("pd_entry_policy")
    revision = values.get("pd_revision")
    if mode is None or policy is None or revision is None:
        print("  Capability prediction unavailable because a required read failed.", flush=True)
    elif policy[0] != 0:
        print("  Special PD policy is active: the reviewed normal Discover Identity path is diverted.", flush=True)
        print("  No normal Identity response or USB4 capability is inferred from this capture.", flush=True)
    elif revision[0] != 2:
        print("  The sampled revision does not select the reviewed UFP-VDO branch (requires PD header revision code 2).", flush=True)
        print("  No USB4 capability conclusion is inferred for this branch.", flush=True)
    elif mode[0] & 0x03:
        print("  The reviewed Identity constructor would advertise USB4 capability (UFP VDO bit 27 set).", flush=True)
    else:
        print("  The reviewed Identity constructor would omit USB4 capability (UFP VDO bit 27 clear).", flush=True)
    print("  This predicts the response builder's choice, not what the Mac received or accepted.", flush=True)
    print("  AD6 is reused by other PD handlers; its current parser context is unverified.", flush=True)
    print("  These reads do not establish negotiated USB mode or link speed.", flush=True)
    if verbose:
        print("  Fixed XDATA reads only. No flash marker, configuration, GPIO, or PHY value was changed by a host write command.", flush=True)
        print("  Observer effect: E4 handling clears bit 1 of CC38 and CC3A; its command result overwrites IDATA 0x6A with 1.", flush=True)
        print("  The reported version marker does not prove the complete image hash.", flush=True)
    return 1 if failures else 0


def decode_enter_usb_prefix(data: bytes) -> tuple[int, int] | None:
    """Recognize a retained PD3 Enter_USB-shaped prefix, without CRC/SOP proof."""
    if len(data) != 6:
        return None
    header = int.from_bytes(data[:2], "little")
    eudo = int.from_bytes(data[2:], "little")
    # Nonextended, one object, revision code 2, data-message type 8.
    if header & 0xF0DF != 0x1088 or eudo & 0x80000000:
        return None
    return (eudo >> 28) & 7, eudo


def decode_identity_buffer(data: bytes) -> int | None:
    """Recognize this firmware's current Identity ACK layout; not a TX trace."""
    if len(data) != 22:
        return None
    header = int.from_bytes(data[:2], "little")
    if header & 0xF1FF != 0x508F or data[2:6] != bytes.fromhex("41 A8 00 FF"):
        return None
    return int.from_bytes(data[18:22], "little")


def run_pd_buffer_check(transport: BotTransport, verbose: bool = False) -> int:
    """Read retained PD buffers, with version and ring-layout guards.

    Evidence: adt-re/src/pd_buffer_evidence.json. This is a sequential read
    of mutable MMIO, not a wire capture or a retained negotiation history.
    """
    failures = 0

    def read(spec):
        nonlocal failures
        result = transport.read(build_e4_cdb(spec), spec.length)
        if result.status == 1:
            failures += 1
            print(f"  {spec.name}: command failed; no value inferred.", flush=True)
            request_sense_once(transport)
            return None
        if len(result.data) != spec.length:
            failures += 1
            print(f"  {spec.name}: short read; no value inferred.", flush=True)
            return None
        return result.data

    print("\nFirmware version", flush=True)
    version = read(USB4_ENTRY_READ_SPECS[0])
    if version is None:
        return 1
    known_version = known_firmware_version(version)
    if known_version is None:
        print(f"  Version mismatch: {hex_bytes(version)}. PD buffer reads were not sent.", flush=True)
        return 1
    print(f"  Controller reports {known_version}.", flush=True)

    def metadata(label):
        print(f"\nPD receive-buffer metadata ({label})", flush=True)
        values = []
        for spec in PD_BUFFER_META_SPECS:
            value = read(spec)
            values.append(value)
            if value is not None:
                print(f"  {spec.name} [0x{spec.address:04X}]: {hex_bytes(value)}", flush=True)
        if any(value is None for value in values):
            return None
        mode, count, consumer = (value[0] for value in values)
        expected_count = 16 if mode & 0x40 else 1
        if count != expected_count or consumer >= count:
            print("  Ring metadata is inconsistent with the reviewed 1-slot/16-slot layout.", flush=True)
            return None
        return mode, count, consumer

    before = metadata("before")
    if before is None:
        print("  PD buffer reads were not sent.", flush=True)
        return 1
    print("\nRetained RX buffer prefixes (header plus first data object)", flush=True)
    slots = []
    for spec in PD_RX_SLOT_SPECS[:before[1]]:
        value = read(spec)
        slots.append(value)
        if value is not None:
            print(f"  {spec.name} [0x{spec.address:04X}]: {hex_bytes(value)}", flush=True)
    print("\nCurrent TX buffer", flush=True)
    tx = read(PD_TX_BUFFER_SPEC)
    if tx is not None:
        print(f"  [0xE420]: {hex_bytes(tx)}", flush=True)
    after = metadata("after")
    if after is None or before != after:
        print("\nPD metadata changed or became unavailable; no buffer decoding is reported.", flush=True)
        return 1

    print("\nCandidate PD messages from retained bytes", flush=True)
    candidates = 0
    for index, value in enumerate(slots):
        decoded = decode_enter_usb_prefix(value) if value is not None else None
        if decoded is None:
            continue
        candidates += 1
        mode, eudo = decoded
        mode_name = {0: "USB2.0", 1: "USB3.2", 2: "USB4"}.get(mode, f"reserved ({mode})")
        print(f"  RX slot {index} candidate Enter_USB: requested USB mode {mode_name}; EUDO=0x{eudo:08X}.", flush=True)
    if not candidates:
        print("  No matching Enter_USB candidate. An earlier request may have been overwritten.", flush=True)
    ufp = decode_identity_buffer(tx) if tx is not None else None
    if ufp is None:
        print("  Current TX buffer does not match the reviewed Identity ACK. An earlier reply may have been overwritten.", flush=True)
    else:
        capability = "SET" if ufp & (1 << 27) else "CLEAR"
        print(f"  Current TX buffer candidate Identity ACK: UFP VDO=0x{ufp:08X}; USB4 capability bit is {capability}.", flush=True)
    print("  Sequential reads can contain torn or stale data even when metadata is unchanged.", flush=True)
    print("  No CRC, SOP channel, timestamps, or message order is captured; these are not proof of transmission, acceptance, or link speed.", flush=True)
    if verbose:
        print("  Observer effect: E4 handling clears bit 1 of CC38 and CC3A; its command result overwrites IDATA 0x6A with 1.", flush=True)
    return 1 if failures else 0


def run_diagnostics(transport: BotTransport, probe_media: bool = False,
                    verbose: bool = False) -> int:
    """Issue only the fixed read commands; return 1 for command/short-read failures."""
    commands = [("standard_inquiry", INQUIRY_CDB, 36)]
    commands.extend((spec.name, build_e4_cdb(spec), spec.length) for spec in READ_SPECS)
    commands.extend((f"primary_config_{index}", build_e0_cdb(index), 128) for index in (0, 1))
    labels = {
        "standard_inquiry": "USB storage identity",
        "firmware_version": "Firmware version",
        "hddpc_control": "Slot-power control (HDDPC)",
        "state_0a89": "Firmware state at 0x0A89",
        "state_0a2a": "Firmware state at 0x0A2A",
        "state_0b27_0b2d": "Firmware state at 0x0B27 through 0x0B2D",
        "state_0b62": "Readiness gate at 0x0B62",
        "state_b480": "Readiness gate at 0xB480",
        "state_0b3b": "Readiness gate at 0x0B3B",
        "state_0b8c": "Readiness gate at 0x0B8C",
        "state_0864_0867": "Port-selection state at 0x0864 through 0x0867",
        "state_0872": "Port 0 phase at 0x0872",
        "state_0894": "Port 1 phase at 0x0894",
        "state_08b6": "Port 2 phase at 0x08B6",
        "state_08d8": "Port 3 phase at 0x08D8",
        "state_05ce": "Logical-unit selection at 0x05CE",
        "state_05b5": "Ready-connection count at 0x05B5",
        "state_0006": "Later readiness condition at 0x0006",
        "primary_config_0": "Primary configuration table 0",
        "primary_config_1": "Primary configuration table 1",
    }
    failures = 0
    for name, cdb, length in commands:
        print(f"\n{labels[name]}", flush=True)
        result = transport.read(cdb, length)
        if result.status == 1:
            failures += 1
            request_sense_once(transport)
            continue
        if len(result.data) != length:
            failures += 1
            print(f"  Short response: {len(result.data)}/{length} bytes; no value is inferred.", flush=True)
            continue
        if name == "standard_inquiry":
            vendor = result.data[8:16].decode("ascii", errors="replace").strip()
            product = result.data[16:32].decode("ascii", errors="replace").strip()
            revision = result.data[32:36].decode("ascii", errors="replace").strip()
            print(f"  INQUIRY vendor={vendor!r} product={product!r} revision={revision!r}", flush=True)
        elif name == "firmware_version":
            known_version = known_firmware_version(result.data)
            if known_version is not None:
                print(f"  PASS: Controller reports {known_version}.", flush=True)
            else:
                print(f"  MISMATCH: Controller reports firmware version {format_firmware_version(result.data)}; known versions are 240129_00_00_00, 260129_00_00_00, and 270129_00_00_00.", flush=True)
            if verbose:
                print("  Detail: The reported version marker does not prove the complete image hash.", flush=True)
        elif name == "hddpc_control":
            print(f"  C656=0x{result.data[0]:02X}; bit 5 is {'SET' if result.data[0] & 0x20 else 'CLEAR'}.", flush=True)
            if verbose:
                print("  This reads the control register; it does not measure the HDDPC pin or slot voltage.", flush=True)
        elif name.startswith("state_"):
            print(f"  Value: {hex_bytes(result.data)}", flush=True)
            if name == "state_0b62" and result.data[0] != 0:
                print("  This nonzero flag can return medium-not-present before the power-on routine.", flush=True)
            elif name == "state_b480" and not result.data[0] & 1:
                print("  Bit 0 is clear. A TEST UNIT READY request can return before the power-on routine.", flush=True)
            elif name == "state_0b3b" and result.data[0] != 0:
                print("  This nonzero flag skips the readiness power-on check.", flush=True)
            elif name == "state_0b8c" and result.data[0] != 0:
                print("  This nonzero flag blocks the enable call inside the readiness power-on check.", flush=True)
        elif name == "primary_config_0":
            checks = validate_config_table(result.data)
            print(f"  Marker {'VALID' if checks['marker_valid'] else 'INVALID'}; checksum {'VALID' if checks['checksum_valid'] else 'INVALID'} (stored=0x{checks['stored_checksum']:02X}, calculated=0x{checks['calculated_checksum']:02X}).", flush=True)
            if not checks["valid"]:
                failures += 1
                print("  This primary table fails the reviewed PDX validity checks; no selected/fallback configuration is inferred.", flush=True)
        elif name == "primary_config_1":
            print(f"  Second table raw marker=0x{result.data[126]:02X}; its schema is not inferred from the first table's 5A rule.", flush=True)
    if probe_media:
        failures += run_media_probe(transport)
    return 1 if failures else 0


def positive_int(value: str) -> int:
    number = int(value, 0)
    if number < 1:
        raise argparse.ArgumentTypeError("Use a positive integer.")
    return number


def timeout_ms(value: str) -> int:
    number = positive_int(value)
    if number > 60000:
        raise argparse.ArgumentTypeError("Use 1 through 60000 milliseconds.")
    return number


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        description="Read fixed ASM2464PDX USB diagnostics for 174c:2461. No flash-program or register-write CDBs.",
        epilog="SPI remains disconnected and bridge reset is released for normal USB operation. Kernel-driver detach is never automatic.",
    )
    parser.add_argument("--list", action="store_true", help="List matching USB descriptor identities without claiming an interface")
    parser.add_argument("--print-python", action="store_true", help="Print this environment's Python path and exit before USB imports or enumeration")
    parser.add_argument("--probe-media", action="store_true", help="Also send one normal TEST UNIT READY, read capacity if ready, and reread HDDPC; firmware may wake the downstream device")
    parser.add_argument("--presence-only", action="store_true", help="Read the version and candidate GPIO2 input for a card-removed/card-inserted comparison")
    parser.add_argument("--version-only", action="store_true", help="Read and report only the six firmware-version bytes without an expected-version comparison")
    parser.add_argument("--initialization-only", action="store_true", help="Read fixed initialization gates, recovery timers, and controller-status inputs for a known firmware version")
    parser.add_argument("--usb4-entry-only", action="store_true", help="Read fixed PD policy and USB4 advertisement inputs for a known firmware version")
    parser.add_argument("--pd-buffers-only", action="store_true", help="Read retained PD receive prefixes and the current Identity transmit buffer for a known firmware version")
    parser.add_argument("--verbose", action="store_true", help="Show raw command bytes, response bytes, USB status, and diagnostic details")
    parser.add_argument("--bus", type=positive_int, help="Select the USB bus reported by --list")
    parser.add_argument("--address", type=positive_int, help="Select the USB address reported by --list")
    parser.add_argument("--timeout-ms", type=timeout_ms, default=2000, help="Per-transfer timeout in milliseconds (default: 2000)")
    parser.add_argument("--detach-kernel-driver", action="store_true", help="Explicitly permit transient kernel-driver detach/capture; macOS may require sudo and re-enumerate the device")
    args = parser.parse_args(argv)
    if args.print_python:
        print(sys.executable)
        return 0
    if args.pd_buffers_only and (args.list or args.version_only or args.presence_only
                                or args.initialization_only or args.usb4_entry_only or args.probe_media):
        parser.error("--pd-buffers-only cannot be combined with another diagnostic mode or --probe-media.")
    if args.usb4_entry_only and (args.list or args.version_only or args.presence_only
                               or args.initialization_only or args.probe_media):
        parser.error("--usb4-entry-only cannot be combined with --list, --version-only, --presence-only, --initialization-only, or --probe-media.")
    if args.initialization_only and (args.list or args.version_only or args.presence_only or args.probe_media):
        parser.error("--initialization-only cannot be combined with --list, --version-only, --presence-only, or --probe-media.")
    if args.version_only and (args.list or args.presence_only or args.probe_media):
        parser.error("--version-only cannot be combined with --list, --presence-only, or --probe-media.")
    if args.list and (args.detach_kernel_driver or args.probe_media or args.presence_only):
        parser.error("--list does not claim an interface or send commands; omit the capture and probe options.")
    if args.presence_only and args.probe_media:
        parser.error("Choose --presence-only or --probe-media.")
    try:
        import libusb_package
        import usb.core

        backend = libusb_package.get_libusb1_backend()
        if backend is None:
            raise SetupError("No bundled libusb backend is available. Run this script with uv run.")
        devices = list(usb.core.find(find_all=True, idVendor=TARGET_VID,
                                     idProduct=TARGET_PID, backend=backend))
        if args.list:
            for device in devices:
                print(f"bus={device.bus} address={device.address} VID:PID={device.idVendor:04x}:{device.idProduct:04x} bcdUSB=0x{device.bcdUSB:04x} bcdDevice=0x{device.bcdDevice:04x}")
            if not devices:
                print("No 174c:2461 devices found.")
            return 0
        device = select_device(devices, args.bus, args.address)
        print(f"Selected bus={device.bus} address={device.address} VID:PID=174c:2461", flush=True)
        print("SPI remains disconnected; bridge reset is released. Only fixed diagnostic CDBs are sent.", flush=True)
        if args.verbose:
            print("The firmware's E4 read handler may change runtime timer controls. No E5 register-write or flash-program commands are sent.", flush=True)
        # Read the existing configuration only. Never call set_configuration or set_interface_altsetting.
        try:
            configuration = device.get_active_configuration()
            interface, out_endpoint, in_endpoint = validate_interface(configuration)
            if args.detach_kernel_driver:
                guard_darwin_detach(device)
        except BaseException:
            import usb.util
            try:
                usb.util.dispose_resources(device)
            except Exception as cleanup_error:
                print(f"USB setup cleanup: {cleanup_error}", file=sys.stderr, flush=True)
            raise
        if args.verbose:
            print(f"Active interface={interface.bInterfaceNumber} alt={interface.bAlternateSetting} bulk-OUT=0x{out_endpoint:02X} bulk-IN=0x{in_endpoint:02X}", flush=True)
        with claim_interface(device, detach_kernel_driver=args.detach_kernel_driver):
            verify_alternate_zero(device, timeout_ms=args.timeout_ms)
            transport = BotTransport(device, out_endpoint, in_endpoint,
                                     timeout_ms=args.timeout_ms,
                                     trace=(lambda message: print(message, flush=True)) if args.verbose else None)
            if args.version_only:
                return run_version_check(transport)
            if args.presence_only:
                return run_presence_check(transport, verbose=args.verbose)
            if args.initialization_only:
                return run_initialization_check(transport, verbose=args.verbose)
            if args.usb4_entry_only:
                return run_usb4_entry_check(transport, verbose=args.verbose)
            if args.pd_buffers_only:
                return run_pd_buffer_check(transport, verbose=args.verbose)
            return run_diagnostics(transport, probe_media=args.probe_media,
                                   verbose=args.verbose)
    except ImportError as error:
        print(f"Missing dependency: {error}. Run this script with uv run.", file=sys.stderr)
        return 2
    except TransportError as error:
        print(f"USB transport stopped: {error}", file=sys.stderr)
        return 2
    except Exception as error:
        print(f"USB diagnostic setup stopped: {error}", file=sys.stderr)
        print("The tool did not reset, reconfigure, clear endpoint halts, or automatically retry the device.", file=sys.stderr)
        if not args.detach_kernel_driver:
            print("If the mass-storage kernel driver owns the interface, capture requires the explicit --detach-kernel-driver option; macOS may also require sudo.", file=sys.stderr)
        return 2


if __name__ == "__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        sys.exit(130)
