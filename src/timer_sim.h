#ifndef TIMER_SIM_H
#define TIMER_SIM_H

/* Set to 1 when the timer interval has elapsed, cleared by the main
 * loop after it services the tick -- the same producer/consumer
 * pattern used with a real hardware timer interrupt flag. */
extern volatile int g_timer_tick;

void Timer_Init(int interval_ms);

/* Call this frequently (e.g. every loop iteration). It checks elapsed
 * time and sets g_timer_tick when the configured interval has passed.
 *
 * On a real MCU this whole check would instead be a hardware timer
 * peripheral firing an interrupt automatically (e.g. SysTick/TIM2 IRQ)
 * with zero CPU polling overhead. We use a portable polling-based
 * software timer here instead of OS-specific interrupt APIs
 * (POSIX SIGALRM, Windows CreateTimerQueueTimer, etc.) so the exact
 * same source file builds and behaves identically on Windows, macOS,
 * and Linux. This "polling timer" design is itself a legitimate and
 * common pattern on simple microcontrollers that lack a free hardware
 * timer channel. */
void Timer_Poll(void);

#endif /* TIMER_SIM_H */
