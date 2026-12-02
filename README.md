# Embedded Environmental Monitoring & Alert System

A firmware-style application written in **C (C99)** that monitors temperature and humidity, keeps a rolling history of readings, raises tiered alerts, and remembers its settings across restarts.

The hardware (sensor, LED, buzzer, serial port, EEPROM) is **simulated in software**, so the project builds and runs on any computer with `gcc`, with no development board required. The application logic is written the way it would be on a real microcontroller, with all hardware access isolated in small driver modules.

---

## Features

- **Periodic sampling:** reads temperature and humidity once per second
- **Rolling statistics:** keeps the last 10 readings in a circular buffer and reports average, minimum and maximum
- **Three-level alert state machine:** `NORMAL` → `WARNING` → `CRITICAL`, based on configurable temperature thresholds
- **Tiered outputs:** the LED turns on at WARNING, the buzzer joins it at CRITICAL
- **Persistent configuration:** thresholds and a boot counter are saved to a simulated EEPROM and reloaded on the next start
- **Graceful shutdown:** `Ctrl+C` saves the configuration before exiting
- **UART-style logging:** every reading is printed through a buffered serial-output driver

---

## How it works

```
        ┌─────────────┐   ┌─────────────┐   ┌──────────────┐   ┌─────────────┐   ┌────────────────┐
 start →│ Timer_Poll  │──▶│ Read sensor │──▶│ Ring buffer  │──▶│  Alert FSM  │──▶│ Update outputs │
        │ 1s elapsed? │   │ (ADC sim)   │   │ avg/min/max  │   │ decide state│   │ GPIO + UART    │
        └──────▲──────┘   └─────────────┘   └──────────────┘   └─────────────┘   └───────┬────────┘
               └─────────────────────────── repeats every second ─────────────────────────┘

 Boot:      load thresholds + boot count from EEPROM
 Shutdown:  save them back to EEPROM
```

| State      | Condition                          | LED | Buzzer |
|------------|------------------------------------|-----|--------|
| `NORMAL`   | temperature < warning threshold    | OFF | OFF    |
| `WARNING`  | warning ≤ temperature < critical   | ON  | OFF    |
| `CRITICAL` | temperature ≥ critical threshold   | ON  | ON     |

Default thresholds: **32 °C** (warning) and **38 °C** (critical).

---

## Project structure

```
embedded-env-monitor/
├── src/
│   ├── main.c          Application logic: boot sequence, main loop, alert state machine
│   ├── gpio_sim.c/.h   GPIO driver (memory-mapped-register style struct) for LED and buzzer
│   ├── uart_sim.c/.h   UART driver with a TX ring buffer
│   ├── adc_sim.c/.h    ADC driver: simulated temperature/humidity sensor with gradual drift
│   ├── eeprom_sim.c/.h Non-volatile storage for thresholds and boot count (backed by a file)
│   ├── timer_sim.c/.h  Portable software timer that sets a tick flag every interval
│   └── ring_buffer.c/.h Fixed-size circular buffer with average/min/max helpers
├── Makefile            Build for Linux/macOS (or Windows with make)
├── build.bat           One-click build for Windows
├── LICENSE
└── README.md
```

`main.c` never touches hardware directly. It only calls the driver functions (`GPIO_WriteLED`, `ADC_ReadTemperature`, `EEPROM_Save`, ...). To move to real hardware, only the `*_sim.c` driver files need to be replaced.

---

## Build and run

You need a C compiler (`gcc`). On Windows, [MinGW-w64](https://www.mingw-w64.org/) or [w64devkit](https://github.com/skeeto/w64devkit) works.

### Windows (PowerShell or Command Prompt)

```
gcc -o env_monitor.exe src\main.c src\gpio_sim.c src\uart_sim.c src\adc_sim.c src\eeprom_sim.c src\timer_sim.c src\ring_buffer.c
.\env_monitor.exe
```

Or just double-click / run `build.bat`, which compiles and starts the program.

> In PowerShell, programs in the current folder must be started with `.\` in front of the name.

### Linux / macOS

```
make
./env_monitor
```

or without `make`:

```
gcc -std=c99 -o env_monitor src/*.c && ./env_monitor
```

The program runs for 15 samples (about 15 seconds) and then exits. Press `Ctrl+C` at any time to stop early; it still saves its configuration.

### Demo mode: see the alerts quickly

With the default thresholds the simulated temperature usually stays `NORMAL`. To watch the alert states change, pass your own thresholds (warning first, then critical):

```
.\env_monitor.exe 24 26
```

Thresholds passed this way are saved like any other setting. Delete `eeprom_sim.bin` to go back to the defaults (32 °C / 38 °C).

### Check persistence

Run the program twice. The second run prints `Config loaded. Boot count = 2`, showing that settings were saved and reloaded.

---

## Sample output

Normal operation (excerpt):

```
[GPIO] Initialized. LED=OFF BUZZER=OFF
[UART] Initialized @ 115200 baud (simulated)
[ADC] Initialized, 12-bit, 2 channels (TEMP, HUMIDITY)
[EEPROM] No saved config found, using defaults (first boot)
=== Environmental Monitoring System Booting ===
Thresholds -> WARNING: 32.0C  CRITICAL: 38.0C
[TIMER] Software timer armed: every 1000 ms (polling mode)
[01] T=24.9C  H=56.8%  avg=24.9C  min=24.9  max=24.9  state=NORMAL
[02] T=24.2C  H=58.6%  avg=24.6C  min=24.2  max=24.9  state=NORMAL
[03] T=23.0C  H=59.8%  avg=24.1C  min=23.0  max=24.9  state=NORMAL
```

Demo mode (`env_monitor 24 26`), excerpt:

```
[CONFIG] Thresholds overridden from command line
Thresholds -> WARNING: 24.0C  CRITICAL: 26.0C
[01] T=25.8C  H=53.3%  avg=25.8C  min=25.8  max=25.8  state=WARNING
>>> STATE TRANSITION: NORMAL -> WARNING
[GPIO] LED  -> ON
[GPIO] BUZZER -> OFF
[05] T=26.1C  H=48.8%  avg=25.8C  min=25.8  max=26.1  state=CRITICAL
>>> STATE TRANSITION: WARNING -> CRITICAL
[GPIO] LED  -> ON
[GPIO] BUZZER -> ON
```

---

## Concepts demonstrated

- **Hardware abstraction layer (HAL):** peripherals are accessed only through driver modules
- **Memory-mapped register pattern:** the GPIO block is a `volatile` struct, the same way registers are modelled on real MCUs
- **Circular (ring) buffers:** fixed memory, no dynamic allocation, used for both sensor history and UART transmit
- **Finite state machine:** explicit states and transitions for the alert logic
- **Timer-driven design:** a tick flag set by the timer and consumed by the main loop
- **Non-volatile storage:** load defaults on first boot, persist configuration on shutdown
- **Embedded-style C:** no `malloc`/`free`, fixed-size buffers, `static` module state, `volatile` for shared flags

---

## Design notes and limitations

- **Simulated hardware.** The sensor values are generated by a bounded random walk, not measured. The EEPROM is a file (`eeprom_sim.bin`).
- **Polling timer.** `timer_sim.c` checks elapsed wall-clock time with `time()`, which has 1-second resolution. This keeps the code portable across Windows, Linux and macOS. On a real microcontroller this would be a hardware timer interrupt whose handler only sets the tick flag.
- **No integrity check on stored config.** A real device would add a checksum or double-buffered write so a power loss during a save cannot corrupt the settings.

## Porting to real hardware

1. Replace `adc_sim.c` with code that reads the MCU's ADC and converts the voltage to °C/%RH.
2. Replace `gpio_sim.c` with register writes to the real LED and buzzer pins.
3. Replace `timer_sim.c` with a hardware timer interrupt that sets `g_timer_tick`.
4. Replace `uart_sim.c` / `eeprom_sim.c` with the MCU's UART and flash/EEPROM drivers.

`main.c` and `ring_buffer.c` stay unchanged.

## Possible improvements

- Watchdog timer that resets the system if the main loop stalls
- Command parser over UART to change thresholds at runtime
- Checksum on the stored configuration
- Hysteresis on the thresholds so the state does not flicker near a boundary
- Port to a real board (for example STM32 or Arduino) and run on FreeRTOS

---

## Author

Om Kulkarni, Electronics & Telecommunication Engineering

Released under the MIT License (see `LICENSE`).
