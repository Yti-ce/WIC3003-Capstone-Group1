# Core/Src — Module Implementation Directory

Each team member implements their assigned `.c` source file in this directory on their own feature branch, matching the shared interfaces declared in `Core/Inc/`:

- `telemetry_ui.c` — **MA RUJIE** (`feat/telemetry-ui`): LPUART1 (`PG7/PG8`) 500 ms telemetry, CLI `RESET\r\n` parser, non-blocking LEDs (`PC7/PB7/PA9`) & Buzzer (`PB3`)
- `sensor_adc.c` — **LIU CHENZE** (`feat/adc-fir`): 12-bit SAR ADC1 (`PA3`) 10 Hz sampling & 4-sample bit-shift FIR filter
- `actuator_pwm.c` — **FAN CHENHAO** (`feat/pwm-servo`): `TIM3_CH1` (`PA6`) 50 Hz PWM driver for SG90 360° continuous servo
- `fsm_core.c` & `exti_safety.c` — **NARMATHAA** (`feat/fsm-exti`): 5-state Deterministic FSM, `EXTI13` (`PC13`) `<1 µs` E-Stop ISR, `volatile` & PRIMASK guards

> **Reminder:** Strictly **zero `HAL_Delay()`** calls anywhere in operational modules. Use `HAL_GetTick()` unsigned delta subtraction `(now - prev) >= INTERVAL_MS`.
