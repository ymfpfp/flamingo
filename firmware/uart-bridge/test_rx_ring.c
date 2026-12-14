/* Host-only C11 checks. This file does not use the Pico SDK or USB hardware. */
#define _POSIX_C_SOURCE 200809L
#include "rx_ring.h"

#include <assert.h>
#include <inttypes.h>
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

_Static_assert(RX_RING_CAPACITY == 16384u, "Review buffer-size changes explicitly");

static uint8_t stream_byte(uint32_t index)
{
    return (uint8_t)(index * 37u + index / 251u);
}

static void check_empty(rx_ring_t *ring)
{
    const uint8_t *data = ring->data;
    assert(rx_ring_peek(ring, &data) == 0);
    assert(data == NULL);
}

static void test_empty_full_and_drops(void)
{
    rx_ring_t ring;
    rx_ring_init(&ring);
    check_empty(&ring);
    rx_ring_consume(&ring, 0);
    check_empty(&ring);
    assert(atomic_load(&ring.dropped) == 0);
    for (uint32_t index = 0; index < RX_RING_CAPACITY; ++index)
        assert(rx_ring_push(&ring, stream_byte(index)));

    const uint8_t *data;
    const size_t count = rx_ring_peek(&ring, &data);
    assert(count == RX_RING_CAPACITY);
    const uint8_t *again;
    assert(rx_ring_peek(&ring, &again) == count && again == data);
    assert(!rx_ring_push(&ring, 0xff));
    assert(!rx_ring_push(&ring, 0xaa));
    assert(atomic_load(&ring.dropped) == 2);
    assert(atomic_load(&ring.head) == RX_RING_CAPACITY);
    assert(atomic_load(&ring.tail) == 0);
    for (uint32_t index = 0; index < RX_RING_CAPACITY; ++index)
        assert(data[index] == stream_byte(index));

    /* The producer owns this counter; its documented uint32_t wrap is valid. */
    atomic_store(&ring.dropped, UINT32_MAX - 1u);
    assert(!rx_ring_push(&ring, 0));
    assert(atomic_load(&ring.dropped) == UINT32_MAX);
    assert(!rx_ring_push(&ring, 0));
    assert(atomic_load(&ring.dropped) == 0);
    rx_ring_consume(&ring, count);
    check_empty(&ring);
    assert(rx_ring_push(&ring, 0x42));
    assert(rx_ring_peek(&ring, &data) == 1 && data[0] == 0x42);
    rx_ring_consume(&ring, 1);
    check_empty(&ring);
}

static void test_partial_usb_acceptance_and_producer_interleaving(void)
{
    rx_ring_t ring;
    rx_ring_init(&ring);
    for (uint8_t value = 0; value < 6; ++value)
        assert(rx_ring_push(&ring, value));
    const uint8_t *data;
    assert(rx_ring_peek(&ring, &data) == 6);

    /* USB has a pointer to six bytes while the producer appends four more. */
    for (uint8_t value = 6; value < 10; ++value)
        assert(rx_ring_push(&ring, value));
    for (uint8_t index = 0; index < 6; ++index)
        assert(data[index] == index);
    assert(atomic_load(&ring.tail) == 0);
    rx_ring_consume(&ring, 0);  /* A USB write that accepted nothing. */
    assert(atomic_load(&ring.tail) == 0);
    rx_ring_consume(&ring, 3);  /* USB accepted only three of the offered six. */
    assert(rx_ring_peek(&ring, &data) == 7);
    for (uint8_t index = 0; index < 7; ++index)
        assert(data[index] == index + 3);
    rx_ring_consume(&ring, 2);
    assert(rx_ring_peek(&ring, &data) == 5);
    for (uint8_t index = 0; index < 5; ++index)
        assert(data[index] == index + 5);
    rx_ring_consume(&ring, 5);
    check_empty(&ring);
    assert(atomic_load(&ring.dropped) == 0);
}

static void test_counter_and_storage_wrap(void)
{
    rx_ring_t ring;
    rx_ring_init(&ring);
    const uint32_t start = UINT32_MAX - 7u;
    /* Seed a valid empty ring just before both counter and storage wrap. */
    atomic_store(&ring.head, start);
    atomic_store(&ring.tail, start);
    check_empty(&ring);
    for (uint32_t index = 0; index < 24; ++index)
        assert(rx_ring_push(&ring, stream_byte(index)));
    const uint8_t *data;
    assert(rx_ring_peek(&ring, &data) == 8);
    for (uint32_t index = 0; index < 8; ++index)
        assert(data[index] == stream_byte(index));
    rx_ring_consume(&ring, 3);
    assert(rx_ring_peek(&ring, &data) == 5);
    for (uint32_t index = 0; index < 5; ++index)
        assert(data[index] == stream_byte(index + 3));
    rx_ring_consume(&ring, 5);
    assert(rx_ring_peek(&ring, &data) == 16);
    for (uint32_t index = 0; index < 16; ++index)
        assert(data[index] == stream_byte(index + 8));
    rx_ring_consume(&ring, 16);
    check_empty(&ring);
    assert(atomic_load(&ring.head) == 16);
    assert(atomic_load(&ring.tail) == 16);
    assert(atomic_load(&ring.dropped) == 0);
}

#define STRESS_BYTES 1000000u

struct stress_context {
    rx_ring_t ring;
    _Atomic bool stop;
    _Atomic bool producer_done;
    _Atomic int failure;
    double deadline;
    uint32_t produced, consumed, rejected_attempts;
};

static double monotonic_seconds(void)
{
    struct timespec now;
    assert(clock_gettime(CLOCK_MONOTONIC, &now) == 0);
    return (double)now.tv_sec + (double)now.tv_nsec / 1000000000.0;
}

static void stop_with_failure(struct stress_context *context, int failure)
{
    atomic_store(&context->failure, failure);
    atomic_store(&context->stop, true);
}

static bool keep_running(struct stress_context *context, uint32_t *iterations)
{
    if (atomic_load(&context->stop))
        return false;
    if ((++*iterations & 16383u) == 0 && monotonic_seconds() >= context->deadline) {
        stop_with_failure(context, 1);
        return false;
    }
    return true;
}

static void *produce(void *argument)
{
    struct stress_context *context = argument;
    uint32_t index = 0, iterations = 0, rejected = 0;
    while (index < STRESS_BYTES && keep_running(context, &iterations)) {
        if (rx_ring_push(&context->ring, stream_byte(index))) {
            ++index;
            if ((index & 1023u) == 0)
                sched_yield();
        } else {
            /* Retrying retains the test input; each rejected push must still
             * increment the production overrun counter exactly once. */
            ++rejected;
            sched_yield();
        }
    }
    context->produced = index;
    context->rejected_attempts = rejected;
    atomic_store_explicit(&context->producer_done, true, memory_order_release);
    return NULL;
}

static void *consume(void *argument)
{
    struct stress_context *context = argument;
    uint32_t index = 0, iterations = 0;
    while (index < STRESS_BYTES && keep_running(context, &iterations)) {
        const uint8_t *data;
        const size_t available = rx_ring_peek(&context->ring, &data);
        if (!available) {
            if (atomic_load_explicit(&context->producer_done, memory_order_acquire)) {
                /* Recheck after acquiring completion: the first empty peek
                 * may have preceded the producer's last release store. */
                if (rx_ring_peek(&context->ring, &data) == 0) {
                    stop_with_failure(context, 2);
                    break;
                }
            }
            sched_yield();
            continue;
        }
        size_t accepted = 1u + index % 127u;
        if (accepted > available)
            accepted = available;
        for (size_t offset = 0; offset < accepted; ++offset) {
            if (data[offset] != stream_byte(index + (uint32_t)offset)) {
                stop_with_failure(context, 3);
                return NULL;
            }
        }
        /* Occasionally leave the peek live while the producer appends. */
        if ((index & 4095u) == 0)
            sched_yield();
        rx_ring_consume(&context->ring, accepted);
        index += (uint32_t)accepted;
    }
    context->consumed = index;
    return NULL;
}

static void test_two_thread_stress(void)
{
    struct stress_context context;
    rx_ring_init(&context.ring);
    atomic_init(&context.stop, false);
    atomic_init(&context.producer_done, false);
    atomic_init(&context.failure, 0);
    context.produced = context.consumed = context.rejected_attempts = 0;
    context.deadline = monotonic_seconds() + 5.0;
    pthread_t producer, consumer;
    assert(pthread_create(&producer, NULL, produce, &context) == 0);
    assert(pthread_create(&consumer, NULL, consume, &context) == 0);
    assert(pthread_join(producer, NULL) == 0);
    assert(pthread_join(consumer, NULL) == 0);
    assert(atomic_load(&context.failure) == 0);
    assert(context.produced == STRESS_BYTES);
    assert(context.consumed == STRESS_BYTES);
    assert(atomic_load(&context.ring.head) == STRESS_BYTES);
    assert(atomic_load(&context.ring.tail) == STRESS_BYTES);
    assert(atomic_load(&context.ring.dropped) == context.rejected_attempts);
    check_empty(&context.ring);
    printf("rx_ring stress: passed (%u bytes; rejected attempts=%" PRIu32 ")\n",
           STRESS_BYTES, context.rejected_attempts);
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    if (strcmp(argv[1], "unit") == 0) {
        test_empty_full_and_drops();
        test_partial_usb_acceptance_and_producer_interleaving();
        test_counter_and_storage_wrap();
        puts("rx_ring unit: passed");
    } else {
        assert(strcmp(argv[1], "stress") == 0);
        test_two_thread_stress();
    }
    return 0;
}
