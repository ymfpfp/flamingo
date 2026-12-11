#!/usr/bin/env python3
"""Check source evidence and execute the selected semantic lifts on host memory.

This verifies the documented expressions and paths. It does not validate the
unrecovered callees, real MMIO behavior, timing, booting, or hardware operation.
"""

import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tempfile


HARNESS = r'''
#include "pdx.h"
#include <assert.h>
#include <string.h>

_Alignas(16) volatile uint8_t pdx_xdata[65536];
bool pdx_ea;
static unsigned cleanup_count, delay_count, on_count, off_count, erase_count;
static uint8_t gate = 1, erase_ok = 1;
static uint16_t last_string;
struct command {
    uint8_t opcode, mode, flags;
    uint32_t address;
    uint16_t count, buffer_offset;
};
static struct command commands[2048];
static unsigned command_count, program_count, busy_status_reads;
static unsigned pending_controller_reads;
static bool force_timeout;
static uint32_t first_program_address;

uint8_t pdx_mmio_read(uint16_t address)
{
    if (address == 0xc8a9) {
        if (pending_controller_reads) {
            --pending_controller_reads;
            return 1;
        }
        PDX_XDATA(address) &= 0xfe;
    }
    return PDX_XDATA(address);
}

void pdx_mmio_write(uint16_t address, uint8_t value)
{
    PDX_XDATA(address) = value;
    if (address != 0xc8a9 || value != 1) return;
    assert(command_count < sizeof commands / sizeof *commands);
    struct command *command = &commands[command_count++];
    command->opcode = PDX_XDATA(0xc8aa);
    command->mode = PDX_XDATA(0xc8ac);
    command->flags = PDX_XDATA(0xc8ad);
    command->address = ((uint32_t)PDX_XDATA(0xc8ab) << 16) |
                       ((uint32_t)PDX_XDATA(0xc8a2) << 8) |
                       PDX_XDATA(0xc8a1);
    command->count = ((uint16_t)PDX_XDATA(0xc8a3) << 8) | PDX_XDATA(0xc8a4);
    command->buffer_offset = ((uint16_t)PDX_XDATA(0xc8ae) << 8) |
                             PDX_XDATA(0xc8af);
    if (command->opcode == 2) {
        if (program_count++ == 0) first_program_address = command->address;
    }
    if (command->opcode == 5) {
        PDX_XDATA(0x7000) = force_timeout || busy_status_reads != 0;
        if (busy_status_reads) --busy_status_reads;
        if (force_timeout) PDX_XDATA(0xcc11) |= 2;
    }
    pending_controller_reads = 2;
}

void pdx_unknown_bank0_c76f(void) { ++cleanup_count; }
void pdx_unknown_bank0_e4c7(uint8_t arg) { assert(arg == 15); ++delay_count; }
void pdx_unknown_bank0_0467(uint8_t arg) { assert(arg == 0x56); ++off_count; }
void pdx_unknown_bank0_046c(uint8_t arg) { assert(arg == 0x56); ++on_count; }
void pdx_unknown_bank0_54e9(uint16_t arg) { last_string = arg; }
uint8_t pdx_unknown_bank1_d381_result_a(void) { return gate; }
void pdx_unknown_bank1_eee7(void) {}
void pdx_unknown_bank0_e301(void) {}
uint8_t pdx_unknown_bank0_c5d0_result_r7(void)
{ ++erase_count; return erase_ok; }

static void clear_memory(void)
{
    memset((void *)pdx_xdata, 0, sizeof pdx_xdata);
    cleanup_count = delay_count = on_count = off_count = erase_count = 0;
    command_count = program_count = busy_status_reads = pending_controller_reads = 0;
    force_timeout = false;
    first_program_address = 0;
    gate = erase_ok = 1;
}

int main(void)
{
    /* Exhaustive selector acceptance and rejection without changing state. */
    for (unsigned selector = 0; selector < 256; ++selector) {
        PDX_XDATA(4) = PDX_XDATA(5) = 0xaa;
        bool valid = (selector & 0x7f) == 0x50 || (selector & 0x7f) == 0x51;
        assert(pdx_selector_bits_window_dbc8((uint8_t)selector) == valid);
        assert(PDX_XDATA(4) == (valid ? (selector & 1) : 0xaa));
        assert(PDX_XDATA(5) == (valid ? (selector >> 7) : 0xaa));
    }
    const uint32_t offsets[] = {0, 0xff00, 0x12345678, UINT32_MAX};
    for (unsigned image = 0; image < 3; ++image) {
        for (unsigned segment = 0; segment < 3; ++segment) {
            for (unsigned j = 0; j < sizeof offsets / sizeof *offsets; ++j) {
                uint32_t expected = offsets[j];
                expected += segment ? 0x10000u : 0x100u;
                if (image) expected += 0x20000u;
                assert(pdx_payload_address(image, segment, offsets[j]) == expected);
            }
        }
        for (unsigned index = 0; index < 256; ++index) {
            uint32_t address = 0xabcdef;
            assert(pdx_config_address(image, index, &address) == (index < 2));
            assert(address == (index < 2 ?
                   (image ? 0x20000u : 0) + index * 0x80u : 0xabcdef));
        }
    }

    /* All byte values exercise the exact GPIO masks. */
    for (unsigned value = 0; value < 256; ++value) {
        PDX_XDATA(0xc65b) = PDX_XDATA(0xc656) = PDX_XDATA(0xc62d) = value;
        PDX_XDATA(0xc657) = PDX_XDATA(0xc65c) = PDX_XDATA(0xc632) = value;
        pdx_gpio_initialize_5196();
        assert(PDX_XDATA(0xc65b) == ((value & 0xd7) | 0x28));
        assert(PDX_XDATA(0xc656) == (value & 0xdf));
        assert(PDX_XDATA(0xc62d) == ((value & 0xe0) | 7));
        assert(PDX_XDATA(0xc657) == (value & 0xfb));
        assert(PDX_XDATA(0xc65c) == ((value & 0xfb) | 4));
        assert(PDX_XDATA(0xc632) == (value & 0xe0));
    }
    clear_memory();
    pdx_enable_e725();
    assert(PDX_XDATA(0xc656) == 0x20 && PDX_XDATA(0xc65b) == 0x20);
    assert(PDX_XDATA(0xc657) == 4 && PDX_XDATA(0xc65c) == 4);
    assert(PDX_XDATA(0x09a4) == 1 && cleanup_count == 1);
    PDX_XDATA(0xc65b) = PDX_XDATA(0xc65c) = PDX_XDATA(0x09a4) = 0;
    pdx_gpio_enable_e02e();
    assert(PDX_XDATA(0xc65b) == 0 && PDX_XDATA(0xc65c) == 0);
    assert(PDX_XDATA(0x09a4) == 0);

    clear_memory();
    pdx_ea = true;
    assert(pdx_main_enable_window_2032() == PDX_MAIN_CONTINUE_20C5);
    assert(!pdx_ea);
    PDX_XDATA(0x0b27) = 1;
    assert(pdx_main_enable_window_2032() == PDX_MAIN_CONTINUE_206D);
    assert(PDX_XDATA(0x0a89) == 2 && cleanup_count == 0);
    PDX_XDATA(0x0a89) = 0;
    PDX_XDATA(0x0a2a) = 4;
    assert(pdx_main_enable_window_2032() == PDX_MAIN_CONTINUE_206D);
    assert(PDX_XDATA(0x0a89) == 1 && PDX_XDATA(2) == 255);
    assert(cleanup_count == 1 && PDX_XDATA(0xc656) == 0x20);

    /* Exhaustive counter boundary and wrap behavior, with no timing claim. */
    for (unsigned old = 0; old < 256; ++old) {
        clear_memory();
        PDX_XDATA(0x0b8a) = old;
        PDX_XDATA(0x0b8b) = 1;
        unsigned next = (old + 1) & 255;
        enum pdx_recovery_exit result = pdx_recovery_window_8fff();
        assert(PDX_XDATA(0x0b8a) == next);
        assert(PDX_XDATA(0x0b8b) == (next < 0x18));
        assert(cleanup_count == (next == 0x15));
        assert(result == (next < 0x18 ? PDX_RECOVERY_RETURN_ZERO :
                          PDX_RECOVERY_CONTINUE_9039));
    }
    clear_memory();
    PDX_XDATA(0x0b8c) = 1;
    PDX_XDATA(0xc656) = PDX_XDATA(0xc657) = 255;
    assert(pdx_recovery_window_8fff() == PDX_RECOVERY_RETURN_ZERO);
    assert(PDX_XDATA(0x0b8c) == 0 && PDX_XDATA(0x0b8b) == 1);
    assert(PDX_XDATA(0xc656) == 0xdf && PDX_XDATA(0xc657) == 0xfb);
    assert(delay_count == 1 && cleanup_count == 1);

    /* Arbitrary non-boolean arguments retain the observed high-bit ORs. */
    for (unsigned arg = 0; arg < 256; ++arg) {
        clear_memory();
        PDX_XDATA(0xc656) = 0x9b;
        pdx_argument_control_dd5f(arg, 0x56);
        assert(PDX_XDATA(0xc656) == ((0x9b & 0xdf) | ((arg & 7) << 5)));
        assert(PDX_XDATA(0xc657) == (arg == 1 ? 4 : 0));
        assert(on_count == (arg == 1) && off_count == (arg != 1));
        assert(last_string == (arg == 1 ? 0x3b05 : 0x3b0c));
    }
    clear_memory();
    gate = 0;
    pdx_argument_control_dd5f(1, 0x56);
    assert(PDX_XDATA(0xc656) == 0 && on_count == 0 && off_count == 0);

    clear_memory();
    assert(!pdx_config_checksum_window_92da());
    uint8_t checksum = 0;
    for (unsigned i = 4; i < 0x7f; ++i) {
        PDX_XDATA(0x7000 + i) = i;
        checksum = (uint8_t)(checksum + i);
    }
    checksum = (uint8_t)(checksum - 0x7e + 0x5a);
    PDX_XDATA(0x707e) = 0x5a;
    PDX_XDATA(0x707f) = checksum;
    assert(pdx_config_checksum_window_92da());
    ++PDX_XDATA(0x7004);
    assert(!pdx_config_checksum_window_92da());
    PDX_XDATA(0x707d) = 0;
    pdx_config_bit7_window_9436();
    assert(PDX_XDATA(0x0b2d) == 0);
    pdx_config_shared_exit_window_948d();
    assert(PDX_XDATA(0x0b2d) == 1 && PDX_XDATA(0x0b30) == 1);

    clear_memory();
    PDX_XDATA(4) = 1;
    PDX_XDATA(0x0ab1) = 0x12;
    PDX_XDATA(0x0ab2) = 0x34;
    PDX_XDATA(0x0b72) = 0x55;
    assert(pdx_program_length_forwarder_e6b6(0x000100) == 1);
    assert(first_program_address == 0x020100 && PDX_XDATA(0x0ace) == 0);
    assert(PDX_XDATA(0x0acf) == 1 && PDX_XDATA(0x0ad0) == 0);
    assert(PDX_XDATA(0x0ad1) == 0x12 && PDX_XDATA(0x0ad2) == 0x34);
    assert(PDX_XDATA(0x0ad8) == 0 && PDX_XDATA(0x0ad9) == 0);
    assert(PDX_XDATA(0x0ada) == 0x55);
    for (unsigned index = 0; index < 3; ++index) {
        PDX_XDATA(0x0213) = index;
        program_count = command_count = 0;
        assert(pdx_config_program_d3a1() == (index < 2 ? 1 : 0));
        if (index < 2) assert(first_program_address == 0x20000u + index * 0x80u);
    }
    assert(erase_count == 1);
    PDX_XDATA(0x0213) = 0;
    erase_ok = 0;
    assert(pdx_config_program_d3a1() == 0);
    assert(erase_count == 2);
    PDX_XDATA(0x0ad4) = 0x87;
    PDX_XDATA(0x0ad5) = 0x65;
    PDX_XDATA(0x0ad6) = 0x43;
    PDX_XDATA(0x0ad7) = 0x21;
    PDX_XDATA(0xc8ac) = 0x94;
    pdx_spi_program_setup_window_b186();
    assert(PDX_XDATA(0xc8aa) == 2 && PDX_XDATA(0xc8ac) == 0x97);
    assert(PDX_XDATA(0xc8a1) == 0x21 && PDX_XDATA(0xc8a2) == 0x43);
    assert(PDX_XDATA(0xc8ab) == 0x65);

    /* Complete driver: command ordering, address/count progression, source
     * offsets, zero length, and both sides of every tested chunk boundary.
     */
    const unsigned limits[] = {1, 64, 85, 128, 255};
    for (unsigned n = 0; n <= 513; ++n) {
        for (unsigned j = 0; j < sizeof limits / sizeof *limits; ++j) {
            clear_memory();
            unsigned limit = limits[j];
            PDX_XDATA(0x0ad8) = n >> 8;
            PDX_XDATA(0x0ad9) = n;
            PDX_XDATA(0x0ada) = limit;
            assert(pdx_page_program_b168(0x123450) == 1);
            unsigned chunks = n ? (n + limit - 1) / limit : 1;
            assert(program_count == chunks && command_count == chunks * 3);
            for (unsigned i = 0; i < chunks; ++i) {
                struct command *write_enable = &commands[3 * i];
                struct command *program = &commands[3 * i + 1];
                struct command *status = &commands[3 * i + 2];
                unsigned remaining = n - i * limit;
                unsigned count = remaining > limit ? limit : remaining;
                assert(write_enable->opcode == 6 && write_enable->count == 0);
                assert(write_enable->address == 0 && write_enable->buffer_offset == 0);
                assert(program->opcode == 2 && program->mode == 3);
                assert(program->flags == 1);
                assert(program->address == 0x123450u + i * limit);
                assert(program->count == count && program->buffer_offset == i * limit);
                assert(status->opcode == 5 && status->count == 1);
                assert(status->address == 0 && status->buffer_offset == 0);
            }
            assert(PDX_XDATA(0x0ad8) == 0 && PDX_XDATA(0x0ad9) == 0);
            assert(PDX_XDATA(0xcc12) == 0 && PDX_XDATA(0xcc13) == 0x59);
            assert(PDX_XDATA(0xcc11) == 2);
        }
    }
    clear_memory();
    PDX_XDATA(0x0ad9) = 33;
    PDX_XDATA(0x0ada) = 16;
    assert(pdx_page_program_b168(0xfffffff0) == 1);
    assert(commands[1].address == 0xfffff0 && commands[4].address == 0);
    assert(commands[7].address == 0x10 && PDX_XDATA(0x0ad7) == 0x10);

    clear_memory();
    busy_status_reads = 3;
    PDX_XDATA(0x0ad9) = PDX_XDATA(0x0ada) = 1;
    assert(pdx_page_program_b168(0x100) == 1);
    assert(command_count == 6 && program_count == 1);
    clear_memory();
    force_timeout = true;
    PDX_XDATA(0x0ad9) = 100;
    PDX_XDATA(0x0ada) = 64;
    assert(pdx_page_program_b168(0x100) == 0);
    assert(program_count == 1 && PDX_XDATA(0x0ad9) == 36);
    assert(PDX_XDATA(0x0ad6) == 1 && PDX_XDATA(0x0ad7) == 64);
    clear_memory();
    force_timeout = true;
    PDX_XDATA(0x0ad9) = 1; /* Zero limit: retain non-progress until failure. */
    assert(pdx_page_program_b168(0x100) == 0);
    assert(program_count == 1 && commands[1].count == 0);
    assert(PDX_XDATA(0x0ad9) == 1 && PDX_XDATA(0x0ad7) == 0);

    /* Opcode-dependent control bits and unrestricted mode OR expression. */
    for (unsigned opcode = 0; opcode < 256; ++opcode) {
        clear_memory();
        PDX_XDATA(0xc8ad) = 1;
        PDX_XDATA(0xc8ac) = 0x94;
        pdx_spi_clear_command_scratch_b7ac();
        pdx_spi_command_bd0b(opcode, 0x42);
        unsigned flags = opcode == 0xbb ? 0xf0 : opcode == 0x3b ? 0x30 :
                         opcode == 0x0b ? 0x10 : 0;
        assert(commands[0].flags == flags);
        assert(commands[0].mode == 0xd6);
        assert(PDX_XDATA(0xc8ad) == 0);
    }
    clear_memory();
    assert(pdx_flash_wait_ready_de8e(0) == 1);
    assert(PDX_XDATA(0xcc12) == 255 && PDX_XDATA(0xcc13) == 255);
    return 0;
}
'''


def main():
    here = Path(__file__).resolve().parent
    repo = here.parents[2]
    evidence = json.loads((here / "evidence.json").read_text())
    source = (repo / evidence["source"]).read_bytes()
    assert hashlib.sha256(source).hexdigest() == evidence["sha256"]
    count = 0
    for routine in evidence["routines"]:
        for window in routine["windows"]:
            start = window["body_start"] + evidence["wrapper_body_offset"]
            end = window["body_end_exclusive"] + evidence["wrapper_body_offset"]
            assert source[start:end] == bytes.fromhex(window["raw_hex"]), routine
            count += 1
    print(f"Verified {count} source windows for {len(evidence['routines'])} C functions.")

    compiler = shutil.which("clang") or shutil.which("cc")
    if not compiler:
        raise SystemExit("A C11 compiler is required for semantic checks.")
    with tempfile.TemporaryDirectory(prefix="adt-re-annotated-") as tmp:
        harness = Path(tmp) / "harness.c"
        executable = Path(tmp) / "check"
        harness.write_text(HARNESS)
        subprocess.run([
            compiler, "-std=c11", "-Wall", "-Wextra", "-Werror", "-I", str(here),
            str(harness), str(here / "pdx_gpio.c"), str(here / "pdx_config.c"),
            str(here / "pdx_updater.c"), "-o", str(executable)
        ], check=True)
        subprocess.run([str(executable)], check=True)
    print("C11 compilation and host semantic assertions passed.")


if __name__ == "__main__":
    main()
