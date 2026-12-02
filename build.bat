@echo off
echo Building env_monitor...
gcc -Wall -Wextra -std=c99 -O2 -o env_monitor.exe src\main.c src\gpio_sim.c src\uart_sim.c src\adc_sim.c src\eeprom_sim.c src\timer_sim.c src\ring_buffer.c
if errorlevel 1 (
  echo Build failed. Make sure gcc is installed and on your PATH.
  pause
  exit /b 1
)
echo Build OK. Starting program...
echo.
env_monitor.exe %*
echo.
pause
