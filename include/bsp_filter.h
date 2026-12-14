#ifndef BSP_FILTER_H
#define BSP_FILTER_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** First-order exponential moving average (EMA) low-pass filter. */
typedef struct {
    float alpha;
    float state;
    bool initialized;
} bsp_ema_t;

void bsp_ema_init(bsp_ema_t *f, float alpha);
void bsp_ema_reset(bsp_ema_t *f);
float bsp_ema_update(bsp_ema_t *f, float sample);

/** Branchless-friendly median-of-3 spike rejection filter for ADC inputs. */
int32_t bsp_median3_i32(int32_t a, int32_t b, int32_t c);

#ifdef __cplusplus
}
#endif

#endif /* BSP_FILTER_H */
