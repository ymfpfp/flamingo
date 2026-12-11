#ifndef FIRMWARE_FLASH_H
#define FIRMWARE_FLASH_H

#include "platform.h"

/* Payload layout used by the running updater. Image selection adds 0x20000;
 * segment selection uses 0x100 or 0x10000. This is not a boot-ROM decoder. */
bool update_decode_selector(uint8_t selector);
uint32_t update_payload_address(uint8_t image_flag, uint8_t segment_flag,
                                uint32_t segment_offset);
bool configuration_flash_address(uint8_t image_flag, uint8_t table_index,
                                 uint32_t *address);
uint8_t update_program_image(uint32_t relative_address);
uint8_t update_program_transfer(uint32_t relative_address);
uint8_t configuration_program_table(void);

/* SPI command parameters live at RAM_SPI_COMMAND_ADDRESS/COUNT. Addresses
 * are transmitted low, middle, high. Transfer counts are stored big-endian. */
void spi_prepare_page_program(void);
void spi_clear_command_parameters(void);
void spi_execute_command(uint8_t opcode, uint8_t mode_bits);
void flash_timer_stop(void);
void flash_timer_start(uint8_t timer_selector, uint16_t reload);
uint8_t flash_wait_ready(uint8_t timeout_argument);

/* Address is passed explicitly; remaining count and maximum chunk size live
 * at RAM_PROGRAM_REMAINING and RAM_PROGRAM_CHUNK_LIMIT. Returns 1 or 0.
 * The reconstructed driver intentionally retains the original edge cases. */
uint8_t flash_program_pages(uint32_t raw_flash_address);

#endif
