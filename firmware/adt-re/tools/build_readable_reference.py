#!/usr/bin/env python3
"""Organize every recovered PDX routine into a named, traceable C reference.

This does not claim a semantic rewrite of unresolved decompiler expressions.
Reviewed names, exact instruction-pattern names, and unresolved routines have
different labels in the catalogue. Identifier changes never alter C operators,
constants, control flow, string literals, or inferred signatures.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import csv
import hashlib
import io
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
REPO = ROOT.parents[1]
IMAGE = ROOT / "images/as_usb4_240129_00_00_00_pdx"
OUTPUT = ROOT / "src/reference"
TOKEN = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'|[A-Za-z_][A-Za-z_0-9]*", re.S)
MARKER = re.compile(r"/\* FUNCTION ([A-Za-z_][A-Za-z_0-9]*) \| CPU 0x([0-9a-f]+) \| body 0x([0-9a-f]+) \| file 0x([0-9a-f]+)\n.*?\*/", re.S)

# Hardware labels describe the accesses seen in this PDX image. Broad register
# page names deliberately do not import undocumented USB/PCIe bit meanings.
XDATA_NAMES = {
    0x0004: ("UPDATE_IMAGE_SELECT", "Updater image selector; zero selects the primary region."),
    0x0005: ("UPDATE_SEGMENT_SELECT", "Updater segment selector; nonzero selects the second segment."),
    0x0a89: ("MAIN_ENABLE_PHASE", "Main enable path state: 0 unprocessed, 1 first path, 2 second path."),
    0x0b8a: ("RECOVERY_ATTEMPT_COUNTER", "Eight-bit counter used by the GPIO recovery path."),
    0x0b8b: ("RECOVERY_ACTIVE_FLAG", "Flag tested by the recovery counter path."),
    0x0b8c: ("RECOVERY_DISABLE_REQUEST", "Pending request consumed before GPIO disable in the recovery path."),
    0x0ad1: ("UPDATE_LENGTH_HIGH", "High byte of the update length forwarded to the page driver."),
    0x0ad2: ("UPDATE_LENGTH_LOW", "Low byte of that update length; this scratch byte has other callers."),
    0x0ad4: ("PROGRAM_ADDRESS_BYTE3", "Most significant byte of page-driver address scratch."),
    0x0ad5: ("PROGRAM_ADDRESS_BYTE2", "Page-driver address scratch, bits 16..23."),
    0x0ad6: ("PROGRAM_ADDRESS_BYTE1", "Page-driver address scratch, bits 8..15."),
    0x0ad7: ("PROGRAM_ADDRESS_BYTE0", "Least significant byte of page-driver address scratch."),
    0x0ad8: ("PROGRAM_REMAINING_HIGH", "High byte of the page-driver remaining length."),
    0x0ad9: ("PROGRAM_REMAINING_LOW", "Low byte of the page-driver remaining length."),
    0x0ada: ("PROGRAM_CHUNK_LIMIT", "Maximum chunk byte count used by the page driver."),
    0x0add: ("SPI_COMMAND_ADDRESS_BYTE3", "Most significant byte of generic SPI command address scratch."),
    0x0ade: ("SPI_COMMAND_ADDRESS_BYTE2", "Generic SPI command address scratch, bits 16..23."),
    0x0adf: ("SPI_COMMAND_ADDRESS_BYTE1", "Generic SPI command address scratch, bits 8..15."),
    0x0ae0: ("SPI_COMMAND_ADDRESS_BYTE0", "Least significant byte of generic SPI command address scratch."),
    0x0ae1: ("SPI_COMMAND_COUNT_HIGH", "High byte of generic SPI command transfer count."),
    0x0ae2: ("SPI_COMMAND_COUNT_LOW", "Low byte of generic SPI command transfer count."),
    0x7000: ("TRANSFER_BUFFER_BEGIN", "Transfer buffer byte; also holds the received SPI status byte."),
    0x707e: ("CONFIG_MARKER_BYTE", "Configuration validation requires this byte to equal 0x5a."),
    0x707f: ("CONFIG_ADDITIVE_CHECKSUM", "Configuration checksum byte compared with sum of 0x7004..0x707e."),
    0xc001: ("REG_UART_TX_DATA", "UART transmit data; the string and hexadecimal writers store bytes here."),
    0xc004: ("REG_UART_FIFO_CONTROL", "UART initializer sets bit 1; other FIFO control meanings remain unresolved."),
    0xc006: ("REG_UART_FIFO_FREE", "Transmit-idle helper waits for the low five bits to equal 0x10."),
    0xc007: ("REG_UART_LINE_CONTROL", "UART initializer clears bit 3; other line control meanings remain unresolved."),
    0xc00e: ("REG_UART_TRANSMIT_STATUS", "Transmit-idle helper waits for the low three bits to become zero."),
    0xc8a1: ("SPI_ADDRESS_LOW", "Controller flash-address bits 0..7."),
    0xc8a2: ("SPI_ADDRESS_MID", "Controller flash-address bits 8..15."),
    0xc8a3: ("SPI_TRANSFER_COUNT_HIGH", "Controller transfer count, high byte."),
    0xc8a4: ("SPI_TRANSFER_COUNT_LOW", "Controller transfer count, low byte."),
    0xc8a9: ("SPI_START_STATUS", "Write 1 to start; the driver waits for bit 0 to clear."),
    0xc8aa: ("SPI_OPCODE", "Controller SPI command byte."),
    0xc8ab: ("SPI_ADDRESS_HIGH", "Controller flash-address bits 16..23."),
    0xc8ac: ("SPI_ADDRESS_MODE", "Low two bits select command addressing mode in the reviewed driver."),
    0xc8ad: ("SPI_TRANSFER_CONTROL", "Controller transfer options; individual bit meanings remain incomplete."),
    0xc8ae: ("SPI_BUFFER_OFFSET_HIGH", "Controller transfer-buffer offset, high byte."),
    0xc8af: ("SPI_BUFFER_OFFSET_LOW", "Controller transfer-buffer offset, low byte."),
    0xca2e: ("REG_UART_SETUP_CA2E", "UART initializer sets bit 0; this register's physical function remains unresolved."),
    0xcc10: ("TIMER_SELECTION", "Reviewed timer helper updates the low three selector bits."),
    0xcc11: ("TIMER_CONTROL_STATUS", "Reviewed timer helper uses command values 4, 2, 1; bit 1 signals expiry."),
    0xcc12: ("TIMER_RELOAD_HIGH", "Timer reload, high byte; physical timer units remain unknown."),
    0xcc13: ("TIMER_RELOAD_LOW", "Timer reload, low byte."),
}
SFR_NAMES = {0x93: "SFR_MEMORY_PAGE", 0x96: "SFR_CODE_BANK"}
PLATFORM_NAMES = {}

# These names summarize manually inspected code or an exact compiler helper.
# Entries do not assert that every inferred C parameter is the original ABI.
KNOWN = {
    (0, 0x0000): ("reset_vector", "startup", "Reset LJMP to compiler runtime startup."),
    (0, 0x0003): ("external_interrupt0_vector", "interrupts", "Vector LJMP to the handler at 0x0e9e."),
    (0, 0x0013): ("external_interrupt1_vector", "interrupts", "Vector LJMP to the handler at 0x454d."),
    (0, 0x0300): ("dispatch_call_to_bank0", "bank_calls", "Select code bank zero and RET into the target placed on the stack."),
    (0, 0x030a): ("restore_code_bank0", "bank_calls", "Restore bank-zero dispatch state and RET."),
    (0, 0x0311): ("dispatch_call_to_bank1", "bank_calls", "Select code bank one and RET into the target placed on the stack."),
    (0, 0x0b04): ("read_paged_pointer", "runtime", "Read CODE or XDATA with temporary SFR93 page selection."),
    (0, 0x0b1f): ("write_paged_pointer", "runtime", "Write XDATA for low pointer tags; restore SFR93 to zero."),
    (0, 0x0b58): ("write_paged_pointer_word", "runtime", "Compiler helper for two-byte paged writes."),
    (0, 0x0c0b): ("read_generic_pointer", "runtime", "Read one byte through a tagged CODE/XDATA/IDATA pointer."),
    (0, 0x0c29): ("write_generic_pointer", "runtime", "Write one byte through a tagged generic pointer."),
    (0, 0x0c40): ("multiply_u16", "runtime", "Compiler unsigned two-byte multiplication helper."),
    (0, 0x0c52): ("divide_u16", "runtime", "Compiler unsigned two-byte division helper."),
    (0, 0x0ca7): ("add_to_generic_pointer_word", "runtime", "Compiler addition to a two-byte memory value."),
    (0, 0x0cbd): ("write_generic_pointer_word", "runtime", "Write two bytes through a tagged generic pointer."),
    (0, 0x0ce1): ("add_u32_register_values", "runtime", "Add R0:R1:R2:R3 to R4:R5:R6:R7, low-byte first with carry."),
    (0, 0x0cee): ("subtract_u32_register_values", "runtime", "Subtract one four-register value from another with borrow."),
    (0, 0x0cfc): ("multiply_u32_register_values", "runtime", "Compiler four-byte multiplication helper."),
    (0, 0x0d4b): ("or_u32_register_values", "runtime", "Bitwise OR of two four-register values."),
    (0, 0x0d65): ("compare_u32_register_values", "runtime", "Four-register comparison through subtract-with-borrow."),
    (0, 0x0d76): ("shift_u32_right", "runtime", "Repeated logical right shift of a four-register value."),
    (0, 0x0d89): ("shift_u32_left", "runtime", "Repeated logical left shift of a four-register value."),
    (0, 0x0dbb): ("load_idata_u32", "runtime", "Load four big-endian IDATA bytes into R4..R7."),
    (0, 0x0dc7): ("load_xdata_u32", "runtime", "Load four big-endian XDATA bytes into R4..R7."),
    (0, 0x0dd3): ("load_idata_u32_second_operand", "runtime", "Load an IDATA long into the second arithmetic operand registers."),
    (0, 0x0de0): ("load_xdata_u32_second_operand", "runtime", "Load an XDATA long into R0..R3."),
    (0, 0x0dfc): ("store_idata_u32", "runtime", "Store R4..R7 as four big-endian IDATA bytes."),
    (0, 0x0e08): ("store_xdata_u32", "runtime", "Store R4..R7 as four big-endian XDATA bytes."),
    (0, 0x0e14): ("advance_dptr_by_scaled_index", "runtime", "Add an eight-bit product to DPTR with carry."),
    (0, 0x0e20): ("load_xdata_generic_pointer", "runtime", "Load a three-byte tagged pointer from XDATA."),
    (0, 0x0e29): ("store_xdata_generic_pointer", "runtime", "Store a three-byte tagged pointer to XDATA."),
    (0, 0x0e32): ("dispatch_u8_switch_table", "runtime", "Consume the call return address and branch through an inline byte-case table."),
    (0, 0x0e58): ("dispatch_u32_switch_table", "runtime", "Consume the call return address and branch through an inline four-byte-case table."),
    (0, 0x0e9e): ("external_interrupt0_handler", "interrupts", "Handler reached through the LJMP at interrupt vector 0x0003."),
    (0, 0x1fe7): ("firmware_main", "application", "Application initialization followed by the continuous event polling loop."),
    (0, 0x43e1): ("initialize_c_runtime", "startup", "Clear IDATA, initialize stack and compiler data tables, then enter firmware_main."),
    (0, 0x454d): ("external_interrupt1_handler", "interrupts", "Handler reached through the LJMP at interrupt vector 0x0013."),
    (0, 0x5196): ("initialize_gpio_outputs", "gpio", "Initialize GPIO masks at C62D/C632/C656/C657/C65B/C65C."),
    (0, 0x5242): ("read_combined_link_status_bits", "controller_90xx", "Combine 9091 bit 0 with 9101 bit 6; physical meaning is not established."),
    (0, 0x5256): ("set_cc32_bit0", "timers", "Set bit zero of register CC32."),
    (0, 0x5259): ("set_indirect_byte_bit0", "runtime", "Set bit zero of the pointed-to byte."),
    (0, 0x5260): ("set_pending_flags_0b62_0b12", "application", "Set the two pending state flags used by the main polling loop."),
    (0, 0x526e): ("read_92f7_high_nibble", "controller_90xx", "Return the high nibble of register 92F7."),
    (0, 0x5365): ("write_uart_hex_byte", "uart", "Byte-verified CPU 5365..538C: encode R7 as two uppercase hexadecimal characters and write them to UART C001."),
    (0, 0x54e9): ("write_uart_string", "uart", "Byte-verified CPU 54E9..5502: read a zero-terminated generic string and write each nonzero byte to UART C001."),
    (0, 0x8fff): ("service_gpio_recovery_counter", "gpio", "Consume recovery flags and select GPIO disable/enable using counter thresholds."),
    (0, 0x928d): ("load_configuration", "configuration", "Load and parse configuration candidates; see reviewed configuration.c."),
    (0, 0xb168): ("program_flash_pages", "flash", "Write-enable, program chunks, and poll SPI flash ready status."),
    (0, 0xb7ac): ("clear_spi_command_scratch", "flash", "Clear the generic SPI command address and count scratch."),
    (0, 0xb7bf): ("clear_spi_command_address", "flash", "Clear the generic SPI command address scratch."),
    (0, 0xb814): ("set_spi_transfer_count", "flash", "Copy a big-endian transfer count to C8A3/C8A4."),
    (0, 0xb83a): ("select_spi_buffer_offset_mode", "flash", "Set C8AD bit zero and address the controller buffer offset."),
    (0, 0xbcb7): ("set_xdata_bit5", "gpio", "Read-modify-write the pointed XDATA byte to set bit 5."),
    (0, 0xbcbe): ("set_xdata_bit2", "gpio", "Read-modify-write the pointed XDATA byte to set bit 2."),
    (0, 0xbd0b): ("execute_spi_command", "flash", "Set opcode/address/count/options, trigger the controller, and wait for completion."),
    (0, 0xce2f): ("apply_early_controller_register_setup", "controller", "Complete byte-checked early setup leaf, including helper DPTR changes and the additional CC38 write; see reviewed controller.c."),
    (0, 0xd3a1): ("program_configuration_table", "configuration", "Select a 128-byte configuration table and invoke the page driver."),
    (0, 0xdb6a): ("program_selected_image_region", "flash", "Add the image-region stride, copy transfer length, and invoke the page driver."),
    (0, 0xdced): ("apply_controller_mode_register", "controller", "Complete byte-checked mode-dependent E7E3 write; preserve unhandled modes when 0B36 bit 5 is set; see reviewed controller.c."),
    (0, 0xde8e): ("wait_for_flash_ready", "flash", "Poll Read Status opcode 05 until ready or timer expiry."),
    (0, 0xe02e): ("enable_gpio_outputs", "gpio", "Set paired GPIO output and direction masks when their first bit is clear."),
    (0, 0xe457): ("start_timer", "timers", "Stop timer, set selection and reload, then write start command."),
    (0, 0xe4e1): ("initialize_uart", "uart", "Byte-verified CPU E4E1..E4FA: set C004 bit 1, clear C007 bit 3, and set CA2E bit 0; CA2E's physical function remains unresolved."),
    (0, 0xe4fb): ("disable_gpio_outputs", "gpio", "Clear the observed GPIO output bits and invoke the cleanup path."),
    (0, 0xe6b6): ("forward_program_length", "flash", "Copy update length to the image program wrapper."),
    (0, 0xe6c9): ("wait_for_uart_transmit_idle", "uart", "Byte-verified CPU E6C9..E6DB: wait for (C006 & 1F) == 10, then for (C00E & 07) == 0; neither loop has a timeout."),
    (0, 0xe725): ("enable_outputs_and_clear_recovery_state", "gpio", "Clear recovery scratch, enable GPIO outputs, and invoke the cleanup path."),
    (0, 0xe824): ("stop_timer", "timers", "Write timer command 4 followed by command 2."),
    (1, 0xdbc8): ("handle_firmware_update_selector", "flash", "Validate update selector and derive image/segment flags."),
    (1, 0xdd5f): ("control_gpio_from_command_arguments", "gpio", "Update GPIO control bits from command arguments, including non-boolean inputs."),
}


def sha(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def json_text(value) -> str:
    return json.dumps(value, indent=2, ensure_ascii=False) + "\n"


def rewrite_identifiers(source: str, replacements: dict[str, str]) -> str:
    return TOKEN.sub(lambda match: replacements.get(match.group(), match.group())
                     if match.group()[0].isalpha() or match.group()[0] == "_" else match.group(), source)


def identifier_tokens(source: str) -> list[str]:
    return [m.group() for m in TOKEN.finditer(source)
            if m.group()[0].isalpha() or m.group()[0] == "_"]


def identifier_skeleton(source: str) -> str:
    return TOKEN.sub(lambda match: "IDENTIFIER" if match.group()[0].isalpha()
                     or match.group()[0] == "_" else match.group(), source)


def parse_functions(directory: Path):
    sections = {}
    for path in sorted(directory.glob("*.c")):
        source = path.read_text()
        markers = list(MARKER.finditer(source))
        for index, marker in enumerate(markers):
            end = markers[index + 1].start() if index + 1 < len(markers) else len(source)
            name = marker.group(1)
            assert name not in sections, f"duplicate C marker: {name}"
            sections[name] = source[marker.end():end].strip() + "\n"
    return sections


def load_instructions(directory: Path):
    instructions = {}
    for line in (directory / "instructions.asm").read_text().splitlines():
        if line.startswith(";"):
            continue
        fields = line.split(None, 4)
        cpu, body, file = (int(s, 16) for s in fields[:3])
        instructions[cpu] = {"cpu": cpu, "body": body, "file": file,
                             "bytes": bytes.fromhex(fields[3]), "text": fields[4]}
    return instructions


def xdata_name(address: int) -> str:
    return PLATFORM_NAMES.get(address, XDATA_NAMES.get(address, (f"XDATA_{address:04X}", ""))[0])


def instruction_pattern_name(code: bytes):
    """Recognize only complete short, linear instruction patterns."""
    match = re.fullmatch(rb"\x90(..)\xe0(?:\xff)?\x22", code, re.S)
    if match:
        address = int.from_bytes(match[1], "big")
        return f"read_{xdata_name(address).lower()}", f"Read XDATA {address:04X} and return."
    match = re.fullmatch(rb"\x90(..)\xf0\x22", code, re.S)
    if match:
        address = int.from_bytes(match[1], "big")
        return f"write_accumulator_to_{xdata_name(address).lower()}", f"Store the accumulator to XDATA {address:04X}."
    match = re.fullmatch(rb"\x90(..)\xef\xf0\x22", code, re.S)
    if match:
        address = int.from_bytes(match[1], "big")
        return f"write_r7_to_{xdata_name(address).lower()}", f"Store R7 to XDATA {address:04X}."
    match = re.fullmatch(rb"\x90(..)\xe4\xf0\x22", code, re.S)
    if match:
        address = int.from_bytes(match[1], "big")
        return f"clear_{xdata_name(address).lower()}", f"Write zero to XDATA {address:04X}."
    match = re.fullmatch(rb"\x90(..)\x74(.)\xf0\x22", code, re.S)
    if match:
        address, value = int.from_bytes(match[1], "big"), match[2][0]
        return f"write_{value:02x}_to_{xdata_name(address).lower()}", f"Write {value:02X} to XDATA {address:04X}."
    match = re.fullmatch(rb"\x90(..)\xe0\x54(.)\xf0\x22", code, re.S)
    if match:
        address, mask = int.from_bytes(match[1], "big"), match[2][0]
        return f"mask_{xdata_name(address).lower()}_with_{mask:02x}", f"AND XDATA {address:04X} with {mask:02X}."
    match = re.fullmatch(rb"\x90(..)\xe0\x54(.)\x44(.)\xf0\x22", code, re.S)
    if match:
        address, mask, bits = int.from_bytes(match[1], "big"), match[2][0], match[3][0]
        return f"modify_{xdata_name(address).lower()}_{mask:02x}_{bits:02x}", f"Write (XDATA {address:04X} AND {mask:02X}) OR {bits:02X}."
    match = re.fullmatch(rb"\x90(..)\x22", code, re.S)
    if match:
        address = int.from_bytes(match[1], "big")
        return f"point_dptr_to_{xdata_name(address).lower()}", f"Load DPTR with {address:04X}."
    match = re.fullmatch(rb"\x7f(.)\x22", code, re.S)
    if match:
        value = match[1][0]
        return f"return_r7_constant_{value:02x}", f"Load R7 with {value:02X} and return."
    if code == b"\x22":
        return "return_immediately", "RET with no preceding instruction."
    if code == b"\x32":
        return "return_from_interrupt", "RETI with no preceding instruction."
    match = re.fullmatch(rb"\xe0\x54(.)\x44(.)\xf0\x22", code, re.S)
    if match:
        mask, bits = match[1][0], match[2][0]
        return f"modify_indirect_xdata_{mask:02x}_{bits:02x}", f"Read/modify/write XDATA at DPTR with AND {mask:02X}, OR {bits:02X}."
    return None


def classify_page(address: int) -> str | None:
    if 0xc620 <= address < 0xc660:
        return "gpio"
    if 0xc890 <= address < 0xc8b0:
        return "flash"
    if 0xcc10 <= address <= 0xcc5f:
        return "timers"
    if 0x9000 <= address < 0x9500:
        return "controller_90xx"
    if address in {0xc001, 0xc004, 0xc006, 0xc007, 0xc00e, 0xca2e}:
        return "uart"
    if address >= 0x8000:
        return f"register_blocks/{address >> 8:02x}xx"
    return None


def module_for(function: dict) -> tuple[str, str]:
    key = (function["bank"], function["entry_cpu_address"])
    if key in KNOWN:
        return KNOWN[key][1], "manually inspected routine or exact compiler helper"
    if function.get("bank_call"):
        return "bank_calls", "verified compiler bank-trampoline table"
    pages = Counter(classify_page(int(ref.split(":")[1], 16))
                    for ref in function["data_references"] if ref.startswith("EXTMEM:"))
    pages.pop(None, None)
    if pages:
        module, _ = pages.most_common(1)[0]
        return module, "inferred from the most represented direct hardware register area"
    if function["entry_cpu_address"] < 0x0e9e and function["bank"] == 0:
        return "runtime", "low common-code helper region; precise purpose may remain unknown"
    return "unresolved", "no justified subsystem classification"


def direct_names(tokens: list[str]):
    replacements = {}
    records = {}
    for old in sorted(set(tokens)):
        match = re.fullmatch(r"(?:DAT_EXTMEM_|uEXTMEM)([0-9a-f]+)", old)
        if match:
            address = int(match[1], 16)
            new = xdata_name(address)
            replacements[old] = new
            records[new] = {"space": "XDATA", "address": address,
                            "description": XDATA_NAMES.get(address, ("", "Unresolved byte; physical semantics are not established."))[1],
                            "status": "reviewed_access_role" if address in XDATA_NAMES or address in PLATFORM_NAMES else "address_only"}
            if address in PLATFORM_NAMES:
                records[new]["platform_symbol"] = PLATFORM_NAMES[address]
                if address not in XDATA_NAMES:
                    records[new]["description"] = "Observed role named in the reviewed platform.h; physical register documentation remains incomplete."
            continue
        match = re.fullmatch(r"(?:DAT_INTMEM_|uINTMEM)([0-9a-f]+)", old)
        if match:
            address = int(match[1], 16)
            new = f"IDATA_{address:02X}"
            replacements[old] = new
            records[new] = {"space": "IDATA", "address": address,
                            "description": "Compiler scratch byte; purpose depends on the current caller.", "status": "address_only"}
            continue
        match = re.fullmatch(r"DAT_SFR_([0-9a-f]+)", old)
        if match:
            address = int(match[1], 16)
            new = SFR_NAMES.get(address, f"SFR_{address:02X}")
            replacements[old] = new
            records[new] = {"space": "SFR", "address": address,
                            "description": "Code bank selector." if address == 0x96 else "Special function register.",
                            "status": "reviewed_access_role" if address in SFR_NAMES else "address_only"}
    # Labels applied by the Ghidra exporter already use readable names.
    for address, (name, description) in XDATA_NAMES.items():
        if name in tokens:
            new = xdata_name(address)
            replacements[name] = new
            records[new] = {"space": "XDATA", "address": address, "description": description,
                             "status": "reviewed_access_role"}
    return replacements, records


def meaningful_local_names(source: str, globals_by_name: dict) -> dict[str, str]:
    """Name a local snapshot only when every assignment names one register."""
    replacements = {}
    candidates = set(re.findall(r"\b(?:bVar|cVar|uVar|pbVar|pcVar|puVar)\d+\b", source))
    for local in sorted(candidates):
        assignments = re.findall(r"\b" + re.escape(local) + r"\s*=\s*([^;]+);", source)
        if not assignments:
            continue
        symbols = set()
        for rhs in assignments:
            expression = rhs.strip()
            if expression.startswith("&"):
                expression = expression[1:].strip()
            if expression not in globals_by_name:
                break
            symbols.add((expression, rhs.strip().startswith("&")))
        else:
            if len(symbols) == 1:
                symbol, pointer = symbols.pop()
                if globals_by_name[symbol]["status"] == "reviewed_access_role":
                    name = symbol.lower() + ("_pointer" if pointer else "_value")
                    if name not in identifier_tokens(source) and name not in replacements.values():
                        replacements[local] = name
    return replacements


def build_files() -> tuple[dict[Path, str], dict]:
    platform = ROOT / "src/platform.h"
    if platform.exists():
        PLATFORM_NAMES.update({int(value, 16): name for name, value in
                              re.findall(r"\b((?:RAM|REG)_[A-Z0-9_]+)\s*=\s*(0x[0-9a-f]+)", platform.read_text())})
    service_roles = defaultdict(list)
    services = ROOT / "src/services.json"
    if services.exists():
        for service in json.loads(services.read_text())["services"]:
            service_roles[(service["bank"], service["cpu_address"])].append(service["service"])
    manifest = json.loads((IMAGE / "manifest.json").read_text())
    original = (REPO / manifest["source_file"]).read_bytes()
    assert sha(original) == manifest["source_sha256"]
    body = original[4:-6]
    functions = []
    all_tokens = []
    for view in ("bank0", "bank1"):
        sections = parse_functions(IMAGE / view)
        instructions = load_instructions(IMAGE / view)
        items = json.loads((IMAGE / view / "functions.json").read_text())
        assert set(sections) == {f["name"] for f in items}
        for item in items:
            function = dict(item)
            function["bank"] = int(view[-1])
            function["view"] = view
            function["source_c"] = sections[item["name"]]
            ins = []
            for extent in item["ranges"]:
                start, length = extent["body_start"], extent["length"]
                assert sha(body[start:start + length]) == extent["sha256"]
                ins.extend(instructions[cpu] for cpu in sorted(instructions)
                           if extent["cpu_start"] <= cpu < extent["cpu_start"] + length)
            function["instructions"] = ins
            module, reason = module_for(function)
            function["module"], function["module_basis"] = module, reason
            functions.append(function)
            all_tokens.extend(identifier_tokens(function["source_c"]))
    assert len(functions) == 1690
    globals_map, global_records = direct_names(all_tokens)
    # Some compiler tail helpers expose their accesses only in Ghidra's C,
    # rather than as direct data references on the short entry block.
    for function in functions:
        if function["module"] != "unresolved":
            continue
        pages = Counter()
        for token in sorted(set(identifier_tokens(function["source_c"]))):
            renamed = globals_map.get(token, token)
            symbol = global_records.get(renamed)
            if symbol and symbol["space"] == "XDATA":
                module = classify_page(symbol["address"])
                if module:
                    pages[module] += 1
        if pages:
            function["module"] = pages.most_common(1)[0][0]
            function["module_basis"] = "inferred from direct register names in the exported C, including shared tails"
    by_original_name = {function["name"]: function for function in functions}
    by_target_for_groups = {(function["bank"], function["entry_cpu_address"]): function for function in functions}
    for pass_number in range(5):
        changed = False
        for function in functions:
            if function["module"] != "unresolved" or not function["calls"]:
                continue
            target_modules = []
            for call in function["calls"]:
                callee = by_original_name.get(call)
                if not callee:
                    continue
                if callee.get("bank_call"):
                    stub = callee["bank_call"]
                    callee = by_target_for_groups.get((stub["target_bank"] if stub["target_cpu_address"] >= 0x8000 else 0,
                                                      stub["target_cpu_address"]))
                    if not callee:
                        continue
                if callee["module"] not in {"unresolved", "runtime", "bank_calls", "diagnostics", "uart", "timers"}:
                    target_modules.append(callee["module"])
            if target_modules and len(set(target_modules)) == 1:
                function["module"] = target_modules[0]
                function["module_basis"] = "inferred from a single non-utility subsystem among resolved callees"
                changed = True
        if not changed:
            break
    names, used = {}, set()
    for function in functions:
        key = (function["bank"], function["entry_cpu_address"])
        pattern = instruction_pattern_name(b"".join(ins["bytes"] for ins in function["instructions"]))
        if key in KNOWN:
            semantic, _, description = KNOWN[key]
            status = "reviewed_alias"
        elif pattern:
            semantic, description = pattern
            status = "exact_instruction_pattern"
        elif key in service_roles:
            role = service_roles[key][0].lower().removeprefix("service_")
            semantic = "unresolved_" + role
            description = "Unresolved callee named for its observed role in reviewed source: " + ", ".join(service_roles[key]) + "."
            status = "unresolved_caller_role"
        elif function.get("bank_call"):
            semantic = f"banked_call_{function['name']}"
            description, status = "Compiler bank call; target is resolved in the catalogue.", "verified_bank_trampoline"
        else:
            semantic = f"unresolved_{function['module'].replace('/', '_')}_b{function['bank']}_{function['entry_cpu_address']:04x}"
            description, status = "Function behavior requires further semantic review.", "unresolved"
        name = "ref_" + semantic
        if name in used:
            name += f"_b{function['bank']}_{function['entry_cpu_address']:04x}"
        used.add(name)
        function["readable_name"], function["name_status"], function["description"] = name, status, description
        names[function["name"]] = name
    by_target = {(f["bank"], f["entry_cpu_address"]): f for f in functions}
    # Bank calls get target-derived names without falsely recovering their ABI.
    for function in functions:
        if not function.get("bank_call"):
            continue
        stub = function["bank_call"]
        target = by_target.get((stub["target_bank"] if stub["target_cpu_address"] >= 0x8000 else 0,
                                stub["target_cpu_address"]))
        if target:
            target_name = target["readable_name"].removeprefix("ref_")
            name = "ref_banked_" + target_name
            if name in used:
                name += f"_at_{function['entry_cpu_address']:04x}"
            used.add(name)
            names[function["name"]] = function["readable_name"] = name
            function["resolved_bank_target"] = target["readable_name"]
            function["description"] = f"Bank-call trampoline targeting {target['readable_name']}."
    replacements = {**globals_map, **names}
    grouped = defaultdict(list)
    catalog = []
    for function in functions:
        transformed = rewrite_identifiers(function["source_c"], replacements)
        local_names = meaningful_local_names(transformed, global_records)
        transformed = rewrite_identifiers(transformed, local_names)
        assert identifier_skeleton(function["source_c"]) == identifier_skeleton(transformed), function["name"]
        # Reversibility is a stronger inventory check than merely counting names.
        reverse = {value: key for key, value in names.items()}
        assert len(reverse) == len(names), "readable function names must be unique"
        original_calls = [t for t in identifier_tokens(function["source_c"]) if t in names]
        transformed_calls = [reverse[t] for t in identifier_tokens(transformed) if t in reverse]
        assert original_calls == transformed_calls, function["name"]
        all_old = set(names) & set(identifier_tokens(transformed))
        assert not all_old, (function["name"], all_old)
        output_path = function["module"] + ".c"
        reviewed_path = None
        if (function["bank"], function["entry_cpu_address"]) in KNOWN:
            if function["module"] in {"application", "startup", "configuration", "flash", "gpio", "controller"}:
                reviewed_path = "../" + {"application": "main", "startup": "startup"}.get(function["module"], function["module"]) + ".c"
            elif function["entry_cpu_address"] in {0x0b04, 0x0b1f, 0x0c0b, 0x0c29} and function["bank"] == 0:
                reviewed_path = "../memory.c"
            elif function["entry_cpu_address"] == 0xe4e1 and function["bank"] == 0:
                reviewed_path = "../uart.c"
        comment = [f"/* FUNCTION {function['readable_name']}",
                   f" * Original: {function['name']}; {function['view']} CPU 0x{function['entry_cpu_address']:04x}; body 0x{function['body_offset']:05x}; file 0x{function['file_offset']:05x}.",
                   f" * Naming: {function['name_status']}. {function['description']}",
                   f" * Grouping: {function['module_basis']}."]
        if reviewed_path:
            comment.append(f" * Read the reviewed implementation in {reviewed_path}; this body remains decompiler pseudocode.")
        accesses = sorted({replacements[t] for t in identifier_tokens(function["source_c"]) if t in globals_map})
        if accesses:
            comment.append(" * Direct named state/register accesses: " + ", ".join(accesses[:12]) + (" ..." if len(accesses) > 12 else "") + ".")
        comment.extend([" */", ""])
        block = "\n".join(comment) + transformed + "\n"
        grouped[output_path].append(block)
        catalog.append({
            "original_name": function["name"], "readable_name": function["readable_name"],
            "name_status": function["name_status"], "description": function["description"],
            "view": function["view"], "cpu_address": function["entry_cpu_address"],
            "body_offset": function["body_offset"], "file_offset": function["file_offset"],
            "module": output_path, "module_basis": function["module_basis"],
            "reviewed_source": reviewed_path,
            "source_export": f"../../images/{IMAGE.name}/{function['view']}/{function['code_path']}",
            "source_ranges": function["ranges"], "data_accesses": accesses,
            "calls": [names.get(name, name) for name in function["calls"]],
            "resolved_bank_target": function.get("resolved_bank_target"),
            "analysis_warnings": function["analysis_warnings"],
            "local_snapshot_names": local_names,
            "reviewed_caller_service_roles": service_roles.get((function["bank"], function["entry_cpu_address"]), []),
            "original_c_sha256": sha(function["source_c"].encode()),
            "transformed_c_sha256": sha(transformed.encode()),
        })
    files = {}
    for relative, blocks in sorted(grouped.items()):
        prefix = "../" if "/" in relative else ""
        files[OUTPUT / relative] = (
            "/* Complete subsystem reference generated by tools/build_readable_reference.py.\n"
            " * Reviewed names and exact-pattern names are labelled per function.\n"
            " * Unresolved functions retain Ghidra expressions, signatures and warnings.\n"
            " * This file is analysis pseudocode. See ../main.c and other reviewed modules first.\n"
            " * Physical meanings of unlabelled register pages remain unknown. */\n"
            f"#include \"{prefix}symbols.h\"\n\n" + "\n".join(blocks))
    header = ["#ifndef PDX_REFERENCE_SYMBOLS_H\n#define PDX_REFERENCE_SYMBOLS_H\n",
              "/* Address-space names for the navigable decompiler reference.\n"
              " * A named role can apply only within the routine that uses this scratch byte.\n"
              " * This byte model does not emulate SFR93 paging. Use ../memory.c for reviewed helpers.\n"
              " * RAM_/REG_ macros here are byte lvalues, unlike the address enums in platform.h. */\n",
              '#include "../../decompiler_types.h"\n',
              "extern volatile uint8_t reference_xdata[65536];\n",
              "extern volatile uint8_t reference_idata[256];\n",
              "extern volatile uint8_t reference_sfr[256];\n",
              "#define REFERENCE_XDATA_BYTE(address) (reference_xdata[(uint16_t)(address)])\n",
              "#define REFERENCE_IDATA_BYTE(address) (reference_idata[(uint8_t)(address)])\n",
              "#define REFERENCE_SFR_BYTE(address) (reference_sfr[(uint8_t)(address)])\n\n"]
    for name, item in sorted(global_records.items(), key=lambda pair: (pair[1]["space"], pair[1]["address"])):
        expression = {"XDATA": "REFERENCE_XDATA_BYTE", "IDATA": "REFERENCE_IDATA_BYTE", "SFR": "REFERENCE_SFR_BYTE"}[item["space"]]
        header.append(f"/* {item['description']} */\n#define {name} {expression}(0x{item['address']:04x})\n")
    header.append("\n#endif\n")
    files[OUTPUT / "symbols.h"] = "".join(header)
    counts = Counter(f["name_status"] for f in catalog)
    module_counts = Counter(f["module"] for f in catalog)
    report = {
        "source_file": manifest["source_file"], "source_sha256": manifest["source_sha256"],
        "generator": "tools/build_readable_reference.py", "function_count": len(catalog),
        "name_status_counts": dict(sorted(counts.items())), "module_counts": dict(sorted(module_counts.items())),
        "global_symbol_count": len(global_records),
        "readable_local_snapshots": sum(len(f["local_snapshot_names"]) for f in catalog),
        "all_function_identifier_occurrences_preserved": True,
        "all_recorded_source_ranges_verified": True,
        "all_non_identifier_c_tokens_preserved": True,
        "functions": catalog, "state_and_register_symbols": global_records,
        "limits": [
            "Grouping by register area is an inference, not a recovered original source module.",
            "Unresolved routines remain decompiler pseudocode even after global names change.",
            "Default Ghidra signatures and memory-space errors remain in this reference.",
            "The reviewed top-level source provides semantic rewrites only for its documented coverage.",
        ]
    }
    files[OUTPUT / "semantic_catalog.json"] = json_text(report)
    index = ["# PDX subsystem reference\n\n",
             "This index covers every discovered routine exactly once.\n",
             "The reviewed source in the parent directory is the reading entry point.\n",
             "This directory organizes the remaining decompiler reference; it does not turn unresolved expressions into verified source.\n\n",
             "| Naming evidence | Routines |\n| --- | ---: |\n"]
    index.extend(f"| {status} | {count} |\n" for status, count in sorted(counts.items()))
    index.extend(["\n## Modules\n\n", "| Module | Routines |\n| --- | ---: |\n"])
    index.extend(f"| [{module}]({module}) | {count} |\n" for module, count in sorted(module_counts.items()))
    index.extend(["\n## Routine index\n\n",
                  "Addresses are CPU addresses within the selected bank. The source hash and exact byte ranges remain in semantic_catalog.json.\n\n",
                  "| Routine | Bank | CPU | Naming evidence |\n| --- | --- | --- | --- |\n"])
    line_numbers = {}
    for path, content in files.items():
        if path.suffix != ".c":
            continue
        for line_number, line in enumerate(content.splitlines(), 1):
            if line.startswith("/* FUNCTION "):
                line_numbers[line.split()[2]] = line_number
    for item in catalog:
        index.append(f"| [{item['readable_name']}]({item['module']}#L{line_numbers[item['readable_name']]}) | {item['view']} | `0x{item['cpu_address']:04x}` | {item['name_status']} |\n")
    files[OUTPUT / "index.md"] = "".join(index)
    stream = io.StringIO()
    writer = csv.DictWriter(stream, fieldnames=["readable_name", "original_name", "view", "cpu_address", "module", "name_status", "description"], lineterminator="\n")
    writer.writeheader()
    for item in catalog:
        writer.writerow({key: f"0x{item[key]:04x}" if key == "cpu_address" else item[key] for key in writer.fieldnames})
    files[OUTPUT / "functions.csv"] = stream.getvalue()
    assert sum(content.count("/* FUNCTION ") for path, content in files.items() if path.suffix == ".c") == len(functions)
    return files, report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="verify source hashes, inventories, and exact regeneration without writing")
    args = parser.parse_args()
    files, report = build_files()
    if args.check:
        failures = [str(path.relative_to(ROOT)) for path, contents in files.items() if not path.exists() or path.read_text() != contents]
        failures.extend(str(path.relative_to(ROOT)) for path in OUTPUT.rglob("*.c") if path not in files)
        if failures:
            raise SystemExit("Reference regeneration differs: " + ", ".join(failures))
    else:
        OUTPUT.mkdir(parents=True, exist_ok=True)
        for path in OUTPUT.rglob("*.c"):
            if path not in files and path.read_text().startswith("/* Complete subsystem reference generated"):
                path.unlink()
        for path, contents in files.items():
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(contents)
    print(json.dumps({"passed": True, "mode": "check" if args.check else "write", "files": len(files),
                      "function_count": report["function_count"], "name_status_counts": report["name_status_counts"],
                      "global_symbols": report["global_symbol_count"],
                      "readable_local_snapshots": report["readable_local_snapshots"]}, indent=2))


if __name__ == "__main__":
    main()
