#include "timer_sim.h"
#include <stdio.h>
#include <time.h>

/*
 * Portable software timer.
 *
 * Real embedded firmware would arm a hardware timer peripheral to
 * fire an interrupt every N milliseconds. To keep this project
 * building identically on Windows / macOS / Linux without relying on
 * an OS-specific interrupt API, we instead track elapsed wall-clock
 * time (via time(), which is 1-second resolution and available on
 * every C compiler, including old MinGW on Windows) and set a flag
 * once the interval has passed. The main loop calls Timer_Poll() on
 * every iteration -- functionally the same producer/consumer flag
 * pattern used with a real ISR, just driven by polling instead of a
 * hardware interrupt.
 *
 * NOTE: time() only has 1-second resolution, which is why this demo
 * uses a 1000ms sample interval. A production system on real hardware
 * would use the MCU's hardware timer for millisecond-or-better
 * resolution.
 */

volatile int g_timer_tick = 0;

static time_t last_tick_time;
static int    interval_sec;

void Timer_Init(int interval_ms) {
    interval_sec   = interval_ms / 1000;
    if (interval_sec < 1) interval_sec = 1;
    last_tick_time = time(NULL);
    printf("[TIMER] Software timer armed: every %d ms (polling mode)\n", interval_ms);
}

void Timer_Poll(void) {
    time_t now = time(NULL);
    if ((now - last_tick_time) >= interval_sec) {
        g_timer_tick = 1;
        last_tick_time = now;
    }
}
