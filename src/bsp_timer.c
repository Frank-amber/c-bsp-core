#include "bsp_timer.h"

void bsp_timer_start(bsp_timer_t *t, uint32_t now_tick, uint32_t period_ticks) {
    if (!t) return;
    t->start_tick = now_tick;
    t->period_ticks = period_ticks;
    t->active = true;
}

void bsp_timer_stop(bsp_timer_t *t) {
    if (!t) return;
    t->active = false;
}

bool bsp_timer_expired(const bsp_timer_t *t, uint32_t now_tick) {
    if (!t || !t->active) {
        return false;
    }
    return (uint32_t)(now_tick - t->start_tick) >= t->period_ticks;
}

bool bsp_timer_poll_periodic(bsp_timer_t *t, uint32_t now_tick) {
    if (!bsp_timer_expired(t, now_tick)) {
        return false;
    }
    t->start_tick += t->period_ticks;
    return true;
}
