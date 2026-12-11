/*
 * Generic memory access helpers from the explicitly labelled PDX image.
 * Source windows and hashes: memory_evidence.json.
 *
 * This interface preserves the observed address-space choice and SFR93
 * changes. It does not infer an ASMedia physical address from SFR93 or claim
 * the original compiler ABI. A callback models a memory instruction. It is
 * not an additional firmware call. No callback accesses hardware by default.
 *
 * The DPTR callbacks receive the complete R2:R1 address and current SFR93.
 * The indirect callbacks receive R1. The board-specific high address bits
 * for MOVX @R1 remain a responsibility of the callback.
 *
 * SFR93 starts with the caller's value. The paged helpers always restore it
 * to zero, rather than its saved value. Ordinary helpers leave it unchanged.
 * The caller must supply the callbacks needed by its selected memory path.
 * Other register and PSW effects are outside this semantic interface.
 */
#ifndef ADT_RE_ANNOTATED_PDX_MEMORY_H
#define ADT_RE_ANNOTATED_PDX_MEMORY_H

#include <stdint.h>

struct pdx_memory_bus {
    void *context;
    volatile uint8_t sfr93;
    uint8_t (*read_code_dptr)(void *context, uint8_t sfr93, uint16_t dptr);
    uint8_t (*read_xdata_dptr)(void *context, uint8_t sfr93, uint16_t dptr);
    void (*write_xdata_dptr)(void *context, uint8_t sfr93,
                             uint16_t dptr, uint8_t value);
    uint8_t (*read_idata_r1)(void *context, uint8_t r1);
    void (*write_idata_r1)(void *context, uint8_t r1, uint8_t value);
    uint8_t (*read_xdata_r1)(void *context, uint8_t sfr93, uint8_t r1);
    void (*write_xdata_r1)(void *context, uint8_t sfr93,
                           uint8_t r1, uint8_t value);
};

uint8_t pdx_paged_read_0b04(struct pdx_memory_bus *bus,
                           uint8_t r3_tag, uint16_t r2_r1);
void pdx_paged_write_0b1f(struct pdx_memory_bus *bus,
                         uint8_t r3_tag, uint16_t r2_r1, uint8_t accumulator);
uint8_t pdx_generic_read_0c0b(struct pdx_memory_bus *bus,
                             uint8_t r3_tag, uint16_t r2_r1);
void pdx_generic_write_0c29(struct pdx_memory_bus *bus,
                           uint8_t r3_tag, uint16_t r2_r1, uint8_t accumulator);

#endif
