#ifndef BSP_TIMER_H
#define BSP_TIMER_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Wrap-around-safe 32-bit millisecond/microsecond software timer. */
typedef struct {
    uint32_t start_tick;
    uint32_t period_ticks;
    bool active;
} bsp_timer_t;

void bsp_timer_start(bsp_timer_t *t, uint32_t now_tick, uint32_t period_ticks);
void bsp_timer_stop(bsp_timer_t *t);
bool bsp_timer_expired(const bsp_timer_t *t, uint32_t now_tick);
bool bsp_timer_poll_periodic(bsp_timer_t *t, uint32_t now_tick);

#ifdef __cplusplus
}
#endif

#endif /* BSP_TIMER_H */
