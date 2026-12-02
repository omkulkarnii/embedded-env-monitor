/* =========================================================================
 * Embedded Environmental Monitoring & Alert System
 * -------------------------------------------------------------------------
 * A bare-metal-style embedded C application demonstrating:
 *   - Hardware Abstraction Layer (HAL) drivers: GPIO, UART, ADC, EEPROM
 *   - Interrupt Service Routine (ISR) driven periodic sampling
 *   - Ring buffer based sensor data logging
 *   - Finite State Machine for alert levels (NORMAL/WARNING/CRITICAL)
 *   - Persistent configuration storage across power cycles (EEPROM sim)
 *   - Graceful shutdown on Ctrl+C (SIGINT) saving state before exit
 *
 * Runs on plain Linux + gcc (no hardware/toolchain needed) by simulating
 * the peripherals; the application/business logic is written exactly the
 * way it would be on a real MCU (e.g. STM32/AVR) using these drivers.
 * =========================================================================*/

/* Must come before any system header so nanosleep() is available on Linux/macOS. */
#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

#include "gpio_sim.h"
#include "uart_sim.h"
#include "adc_sim.h"
#include "eeprom_sim.h"
#include "timer_sim.h"
#include "ring_buffer.h"

/* Portable "idle the CPU a little" helper -- stands in for a real
 * MCU's low-power sleep mode between interrupts. Uses the native
 * sleep call on each platform since there's no single header that
 * provides sub-second sleep on both Windows and POSIX systems. */
#if defined(_WIN32)
    #include <windows.h>
    static void idle_sleep_ms(int ms) { Sleep(ms); }
#else
    #include <time.h>
    static void idle_sleep_ms(int ms) {
        struct timespec ts = { ms / 1000, (long)(ms % 1000) * 1000000L };
        nanosleep(&ts, NULL);
    }
#endif

#define SAMPLE_INTERVAL_MS 1000
#define MAX_SAMPLES_DEMO   15   /* auto-stop after this many samples for the demo */

typedef enum {
    STATE_NORMAL = 0,
    STATE_WARNING,
    STATE_CRITICAL
} SystemState;

static const char *state_name(SystemState s) {
    switch (s) {
        case STATE_NORMAL:   return "NORMAL";
        case STATE_WARNING:  return "WARNING";
        case STATE_CRITICAL: return "CRITICAL";
    }
    return "UNKNOWN";
}

static volatile sig_atomic_t g_shutdown_requested = 0;
static Config g_config;

static void sigint_handler(int signum) {
    (void)signum;
    g_shutdown_requested = 1;
}

/* Alert FSM: decides system state from the latest temperature reading
 * against thresholds loaded from (simulated) EEPROM, and drives the
 * LED/buzzer outputs accordingly. */
static SystemState evaluate_state(float temperature) {
    if (temperature >= g_config.temp_critical_threshold) return STATE_CRITICAL;
    if (temperature >= g_config.temp_warning_threshold)  return STATE_WARNING;
    return STATE_NORMAL;
}

static void apply_outputs(SystemState state) {
    switch (state) {
        case STATE_NORMAL:
            GPIO_WriteLED(0);
            GPIO_WriteBuzzer(0);
            break;
        case STATE_WARNING:
            GPIO_WriteLED(1);
            GPIO_WriteBuzzer(0);
            break;
        case STATE_CRITICAL:
            GPIO_WriteLED(1);
            GPIO_WriteBuzzer(1);
            break;
    }
}

int main(int argc, char *argv[]) {
    char line[96];
    RingBuffer temp_log;
    SystemState state = STATE_NORMAL, prev_state = STATE_NORMAL;
    int sample_count = 0;

    /* --- System initialization (mirrors a real firmware boot sequence) */
    signal(SIGINT, sigint_handler);
    GPIO_Init();
    UART_Init();
    ADC_Init();
    EEPROM_Load(&g_config);

    /* Optional demo mode: env_monitor <warning_C> <critical_C>
     * Overrides the thresholds so WARNING/CRITICAL can be shown quickly. */
    if (argc >= 3) {
        float w = (float)atof(argv[1]);
        float c = (float)atof(argv[2]);
        if (w > 0.0f && c > w) {
            g_config.temp_warning_threshold  = w;
            g_config.temp_critical_threshold = c;
            printf("[CONFIG] Thresholds overridden from command line\n");
        } else {
            printf("[CONFIG] Ignored invalid thresholds (need 0 < warning < critical)\n");
        }
    }
    RB_Init(&temp_log);

    UART_SendString("=== Environmental Monitoring System Booting ===\r\n");
    snprintf(line, sizeof(line), "Thresholds -> WARNING: %.1fC  CRITICAL: %.1fC\r\n",
             g_config.temp_warning_threshold, g_config.temp_critical_threshold);
    UART_SendString(line);
    UART_Flush();

    Timer_Init(SAMPLE_INTERVAL_MS);   /* arm periodic sampling interrupt */

    /* --- Main super-loop --------------------------------------------- */
    while (!g_shutdown_requested && sample_count < MAX_SAMPLES_DEMO) {

        Timer_Poll();   /* check whether the sampling interval has elapsed */

        if (g_timer_tick) {          /* work deferred out of the ISR */
            g_timer_tick = 0;
            sample_count++;

            float temperature = ADC_ReadTemperature();
            float humidity    = ADC_ReadHumidity();
            RB_Push(&temp_log, temperature);

            state = evaluate_state(temperature);

            snprintf(line, sizeof(line),
                     "[%02d] T=%.1fC  H=%.1f%%  avg=%.1fC  min=%.1f  max=%.1f  state=%s\r\n",
                     sample_count, temperature, humidity,
                     RB_Average(&temp_log), RB_Min(&temp_log), RB_Max(&temp_log),
                     state_name(state));
            UART_SendString(line);
            UART_Flush();

            if (state != prev_state) {
                snprintf(line, sizeof(line), ">>> STATE TRANSITION: %s -> %s\r\n",
                         state_name(prev_state), state_name(state));
                UART_SendString(line);
                UART_Flush();
                prev_state = state;
            }

            apply_outputs(state);
        }

        idle_sleep_ms(50); /* idle the CPU between interrupts, like a real MCU sleep mode */
    }

    /* --- Graceful shutdown: persist state, like a real device does on
     *     power-loss detection or a controlled reset. */
    UART_SendString("=== Shutting down, saving configuration to EEPROM ===\r\n");
    UART_Flush();
    EEPROM_Save(&g_config);
    GPIO_WriteLED(0);
    GPIO_WriteBuzzer(0);

    printf("\nDone. Run again to see boot_count persist across runs.\n");
    return 0;
}
