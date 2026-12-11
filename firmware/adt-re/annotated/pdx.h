/*
 * Readable semantic lifts from AS_USB4_240129_00_00_00  PDX.bin.
 * SHA-256: 8b441038aeaeee522a2c1325e74902322f5fb2bb3294779635d55f24c2ab5982
 *
 * These files explain selected verified instruction ranges. They are not the
 * vendor source and are not a complete, linkable replacement firmware.
 * Function suffixes identify original CPU addresses. Body offsets and byte
 * ranges are recorded in evidence.json. Names express observations; addresses
 * remain part of the names wherever the hardware meaning is not established.
 *
 * pdx_xdata models the 8051 external data address space. On a host it is an
 * array, not a hardware mapping. No code here opens a device. The verification
 * script supplies MMIO bindings that model the controller entirely in memory.
 * pdx_unknown_* declarations deliberately retain calls whose complete behavior
 * has not been recovered. Their C arguments summarize the observed registers;
 * they do not claim to be the original C ABI.
 */
#ifndef ADT_RE_ANNOTATED_PDX_H
#define ADT_RE_ANNOTATED_PDX_H

#include <stdbool.h>
#include <stdint.h>

extern volatile uint8_t pdx_xdata[65536];
extern bool pdx_ea; /* 8051 IE.7, the global interrupt-enable bit. */
#define PDX_XDATA(address) (pdx_xdata[(uint16_t)(address)])

/* Bind these to the modeled MMIO bus when executing the flash driver. They
 * represent MOVX reads/writes, not extra firmware calls. Tests implement the
 * controller's self-clearing trigger and status delivery through this bus.
 */
uint8_t pdx_mmio_read(uint16_t address);
void pdx_mmio_write(uint16_t address, uint8_t value);

void pdx_gpio_initialize_5196(void);
void pdx_set_bit5_bcb7(uint16_t xdata_address);
void pdx_set_bit2_bcbe(uint16_t xdata_address);
void pdx_gpio_enable_e02e(void);
void pdx_enable_e725(void);
void pdx_disable_e4fb(void);

enum pdx_main_enable_exit {
    PDX_MAIN_CONTINUE_206D,
    PDX_MAIN_CONTINUE_20C5
};
enum pdx_main_enable_exit pdx_main_enable_window_2032(void);

enum pdx_recovery_exit {
    PDX_RECOVERY_RETURN_ZERO,
    PDX_RECOVERY_CONTINUE_9039
};
enum pdx_recovery_exit pdx_recovery_window_8fff(void);
void pdx_argument_control_dd5f(uint8_t r7_argument, uint8_t r5_argument);

bool pdx_config_checksum_window_92da(void);
void pdx_config_bit7_window_9436(void);
void pdx_config_shared_exit_window_948d(void);

/* This fragment performs selector validation and stores only its two bits.
 * The remaining packet checks and original return statuses are not included.
 */
bool pdx_selector_bits_window_dbc8(uint8_t selector);
uint32_t pdx_payload_address(uint8_t image_flag, uint8_t segment_flag,
                             uint32_t segment_offset);
bool pdx_config_address(uint8_t image_flag, uint8_t table_index,
                        uint32_t *address);
uint8_t pdx_program_image_db6a(uint32_t relative_address);
uint8_t pdx_program_length_forwarder_e6b6(uint32_t relative_address);
uint8_t pdx_config_program_d3a1(void);
void pdx_spi_program_setup_window_b186(void);
void pdx_spi_clear_command_scratch_b7ac(void);
void pdx_spi_command_bd0b(uint8_t opcode, uint8_t mode_bits);
void pdx_timer_stop_e824(void);
void pdx_timer_start_e457(uint8_t timer_selector, uint16_t reload);
uint8_t pdx_flash_wait_ready_de8e(uint8_t timeout_argument);
uint8_t pdx_page_program_b168(uint32_t raw_flash_address);

/* Calls that remain opaque. Bank 0 is the full first code bank; bank 1 uses
 * CPU addresses 0x8000..0xffff in the recovered mapping.
 */
void pdx_unknown_bank0_c76f(void);
void pdx_unknown_bank0_e4c7(uint8_t r7_argument);
void pdx_unknown_bank0_0467(uint8_t r7_argument);
void pdx_unknown_bank0_046c(uint8_t r7_argument);
void pdx_unknown_bank0_54e9(uint16_t code_string_address);
uint8_t pdx_unknown_bank1_d381_result_a(void);
void pdx_unknown_bank1_eee7(void);
void pdx_unknown_bank0_e301(void);
uint8_t pdx_unknown_bank0_c5d0_result_r7(void);

#endif
