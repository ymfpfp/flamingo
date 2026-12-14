// SPDX-License-Identifier: MIT
#ifndef FLAMINGO_UART_RX_RING_H
#define FLAMINGO_UART_RX_RING_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdatomic.h>

#define RX_RING_CAPACITY 16384u

_Static_assert((RX_RING_CAPACITY & (RX_RING_CAPACITY - 1u)) == 0,
               "The RX ring capacity must be a power of two.");
_Static_assert(sizeof(_Atomic uint32_t) == sizeof(uint32_t),
               "The RX ring requires native 32-bit atomic storage.");

/* One IRQ producer owns head and dropped; one USB consumer owns tail.
 * Counters wrap modulo 2^32. Capacity divides that range, so index masking
 * remains valid across counter wrap. No atomic read/modify/write is required.
 */
typedef struct {
    uint8_t data[RX_RING_CAPACITY];
    _Atomic uint32_t head;
    _Atomic uint32_t tail;
    _Atomic uint32_t dropped;
} rx_ring_t;

static inline void rx_ring_init(rx_ring_t *ring)
{
    atomic_init(&ring->head, 0);
    atomic_init(&ring->tail, 0);
    atomic_init(&ring->dropped, 0);
}

static inline bool rx_ring_push(rx_ring_t *ring, uint8_t byte)
{
    const uint32_t head = atomic_load_explicit(&ring->head, memory_order_relaxed);
    const uint32_t tail = atomic_load_explicit(&ring->tail, memory_order_acquire);
    if (head - tail >= RX_RING_CAPACITY) {
        const uint32_t dropped = atomic_load_explicit(&ring->dropped, memory_order_relaxed);
        atomic_store_explicit(&ring->dropped, dropped + 1u, memory_order_relaxed);
        return false;
    }
    ring->data[head & (RX_RING_CAPACITY - 1u)] = byte;
    atomic_store_explicit(&ring->head, head + 1u, memory_order_release);
    return true;
}

/* The returned bytes remain owned by the consumer until consume().
 * Empty rings return zero and set *out to NULL.
 */
static inline size_t rx_ring_peek(rx_ring_t *ring, const uint8_t **out)
{
    const uint32_t tail = atomic_load_explicit(&ring->tail, memory_order_relaxed);
    const uint32_t head = atomic_load_explicit(&ring->head, memory_order_acquire);
    const uint32_t available = head - tail;
    if (!available) {
        *out = NULL;
        return 0;
    }
    const uint32_t index = tail & (RX_RING_CAPACITY - 1u);
    const uint32_t contiguous = RX_RING_CAPACITY - index;
    *out = &ring->data[index];
    return available < contiguous ? available : contiguous;
}

/* Precondition: count does not exceed the bytes returned by the prior peek.
 * Publish only bytes that the USB stack accepted and copied.
 */
static inline void rx_ring_consume(rx_ring_t *ring, size_t count)
{
    const uint32_t tail = atomic_load_explicit(&ring->tail, memory_order_relaxed);
    atomic_store_explicit(&ring->tail, tail + (uint32_t)count, memory_order_release);
}

#endif
