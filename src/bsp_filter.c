#include "bsp_filter.h"

void bsp_ema_init(bsp_ema_t *f, float alpha) {
    if (!f) return;
    if (alpha < 0.001f) alpha = 0.001f;
    if (alpha > 1.0f) alpha = 1.0f;
    f->alpha = alpha;
    f->state = 0.0f;
    f->initialized = false;
}

void bsp_ema_reset(bsp_ema_t *f) {
    if (!f) return;
    f->state = 0.0f;
    f->initialized = false;
}

float bsp_ema_update(bsp_ema_t *f, float sample) {
    if (!f) return sample;
    if (!f->initialized) {
        f->state = sample;
        f->initialized = true;
        return f->state;
    }
    f->state = f->alpha * sample + (1.0f - f->alpha) * f->state;
    return f->state;
}

int32_t bsp_median3_i32(int32_t a, int32_t b, int32_t c) {
    if ((a >= b && a <= c) || (a <= b && a >= c)) return a;
    if ((b >= a && b <= c) || (b <= a && b >= c)) return b;
    return c;
}
