#!/usr/bin/env python3
"""Give reviewed algorithm modules the named interfaces used by src/main.c.

This does not decompile or guess code. It materializes the reviewed flash and
memory algorithms with the shared source interface and symbolic addresses.
"""
from pathlib import Path
import json
import re

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src"

FLASH_NAMES = {
    "pdx_selector_bits_window_dbc8": "update_decode_selector",
    "pdx_payload_address": "update_payload_address",
    "pdx_config_address": "configuration_flash_address",
    "pdx_program_image_db6a": "update_program_image",
    "pdx_program_length_forwarder_e6b6": "update_program_transfer",
    "pdx_config_program_d3a1": "configuration_program_table",
    "pdx_spi_program_setup_window_b186": "spi_prepare_page_program",
    "pdx_spi_clear_command_scratch_b7ac": "spi_clear_command_parameters",
    "pdx_spi_command_bd0b": "spi_execute_command",
    "pdx_timer_stop_e824": "flash_timer_stop",
    "pdx_timer_start_e457": "flash_timer_start",
    "pdx_flash_wait_ready_de8e": "flash_wait_ready",
    "pdx_page_program_b168": "flash_program_pages",
    "pdx_mmio_read": "register_read",
    "pdx_mmio_write": "register_write",
    "load_xdata_be32": "ram_read_u32",
    "store_xdata_be32": "ram_write_u32",
    "load_xdata_be16": "ram_read_u16",
    "store_xdata_be16": "ram_write_u16",
}


def symbolic_addresses(text):
    header = (SRC / "platform.h").read_text()
    names = {int(value, 16): name for name, value in
             re.findall(r"\b((?:RAM|REG)_[A-Z0-9_]+)\s*=\s*(0x[0-9a-f]+)", header)}
    # Replace only executable expressions. Preserve source addresses in comments.
    parts = re.split(r"(/\*.*?\*/)", text, flags=re.S)
    for i in range(0, len(parts), 2):
        parts[i] = re.sub(
            r"\b(RAM8|register_read|register_write|ram_read_u32|ram_write_u32|ram_read_u16|ram_write_u16)"
            r"(\(\s*)(0x[0-9a-fA-F]+)\b",
            lambda m: m.group(1) + m.group(2) +
                names.get(int(m.group(3), 16), m.group(3)), parts[i])
    return "".join(parts)


def main():
    text = (ROOT / "annotated/pdx_updater.c").read_text()
    text = text.replace('#include "pdx.h"', '#include "flash.h"')
    for old, new in FLASH_NAMES.items():
        text = re.sub(r"\b" + re.escape(old) + r"\b", new, text)
    text = text.replace("PDX_XDATA", "RAM8")
    text = text.replace("pdx_unknown_bank0_e301()",
                        "firmware_service_run(SERVICE_PREPARE_CONFIGURATION_PROGRAM)")
    text = text.replace("pdx_unknown_bank0_c5d0_result_r7()",
                        "firmware_service_result(SERVICE_CONFIGURATION_PROGRAM_GATE)")
    (SRC / "flash.c").write_text("/* Reviewed flash algorithms. Reproduce with tools/build_curated_sources.py.\n"
                                " * Full byte evidence remains in ../annotated/evidence.json. */\n" +
                                symbolic_addresses(text))

    for extension in ("h", "c"):
        text = (ROOT / f"annotated/pdx_memory.{extension}").read_text()
        for old, new in {
            "pdx_memory.h": "memory.h", "PDX_MEMORY": "FIRMWARE_MEMORY",
            "pdx_memory_bus": "firmware_memory_bus",
            "pdx_paged_read_0b04": "memory_read_paged",
            "pdx_paged_write_0b1f": "memory_write_paged",
            "pdx_generic_read_0c0b": "memory_read_generic",
            "pdx_generic_write_0c29": "memory_write_generic",
            "r3_tag": "space_tag", "r2_r1": "address",
        }.items():
            text = text.replace(old, new)
        text = text.replace("Source windows and hashes: memory_evidence.json.",
                            "Source windows and hashes: ../annotated/memory_evidence.json.")
        (SRC / f"memory.{extension}").write_text(text)
    (SRC / "curated_aliases.json").write_text(json.dumps(FLASH_NAMES, indent=2) + "\n")


if __name__ == "__main__":
    main()
