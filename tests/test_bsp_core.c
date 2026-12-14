#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "bsp_crc16.h"
#include "bsp_filter.h"
#include "bsp_pid.h"
#include "bsp_ringbuf.h"
#include "bsp_timer.h"

static void test_ringbuf(void) {
    uint8_t storage[8];
    bsp_ringbuf_t rb;
    assert(!bsp_ringbuf_init(&rb, storage, 6));
    assert(bsp_ringbuf_init(&rb, storage, 8));
    const uint8_t msg[5] = {1, 2, 3, 4, 5};
    assert(bsp_ringbuf_write(&rb, msg, 5) == 5);
    uint8_t out[8] = {0};
    assert(bsp_ringbuf_read(&rb, out, 3) == 3);
    assert(out[0] == 1 && out[1] == 2 && out[2] == 3);
    const uint8_t msg2[6] = {10, 20, 30, 40, 50, 60};
    assert(bsp_ringbuf_write(&rb, msg2, 6) == 6);
    assert(!bsp_ringbuf_push(&rb, 99));
    assert(bsp_ringbuf_read(&rb, out, 8) == 8);
    const uint8_t expected[8] = {4, 5, 10, 20, 30, 40, 50, 60};
    assert(memcmp(out, expected, 8) == 0);
}

static void test_crc16(void) {
    const uint8_t req[6] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x0A};
    assert(bsp_crc16_modbus(req, sizeof(req)) == 0xCDC5U);
}

static void test_pid(void) {
    bsp_pid_t pid;
    bsp_pid_init(&pid, 2.0f, 1.0f, 0.1f, -10.0f, 10.0f, 0.5f);
    float plant = 0.0f;
    for (int i = 0; i < 200; ++i) {
        float u = bsp_pid_step(&pid, 5.0f, plant, 0.05f);
        assert(u >= -10.0f && u <= 10.0f);
        plant += 0.05f * (u - 0.5f * plant);
    }
    assert(fabsf(plant - 5.0f) < 0.05f);
}

static void test_filters(void) {
    bsp_ema_t ema;
    bsp_ema_init(&ema, 0.25f);
    assert(fabsf(bsp_ema_update(&ema, 10.0f) - 10.0f) < 1e-5f);
    assert(fabsf(bsp_ema_update(&ema, 14.0f) - 11.0f) < 1e-5f);
    assert(bsp_median3_i32(100, 4095, 102) == 102);
    assert(bsp_median3_i32(-5, 10, 3) == 3);
}

static void test_timer_wraparound(void) {
    bsp_timer_t t;
    bsp_timer_start(&t, 0xFFFFFFF0U, 32U);
    assert(!bsp_timer_expired(&t, 0xFFFFFFFFU));
    assert(!bsp_timer_expired(&t, 0x0000000EU));
    assert(bsp_timer_expired(&t, 0x00000010U));
    assert(bsp_timer_poll_periodic(&t, 0x00000010U));
    assert(!bsp_timer_expired(&t, 0x00000020U));
}

int main(void) {
    test_ringbuf();
    test_crc16();
    test_pid();
    test_filters();
    test_timer_wraparound();
    printf("All c-bsp-core unit tests passed.\n");
    return 0;
}
