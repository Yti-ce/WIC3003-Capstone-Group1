# WIC3003 Capstone Project — Group 1 (Option 1)

**Smart Industrial Environmental & Thermal Safety Node**  
**Target Platform:** ST NUCLEO-L552ZE-Q (Arm Cortex-M33) | **IDE:** Keil MDK + STM32CubeMX  
**Course:** WIC3003 Embedded System Programming, Universiti Malaya

![System Architecture](docs/arch_diagram.png)

## Group 1 Roster & Module Ownership

| Member | Matric ID | Branch | Owned Files | Responsibility |
| :--- | :--- | :--- | :--- | :--- |
| **MA RUJIE** *(Leader)* | `22075462` | `feat/telemetry-ui` | `system_config.h`, `telemetry_ui.c/.h` | Architecture, GitHub integration, LPUART1 telemetry + CLI `RESET`, non-blocking LEDs & Buzzer |
| **LIU CHENZE** | `22086101` | `feat/adc-fir` | `sensor_adc.c/.h` | ADC1 12-bit SAR (`PA3`), 10 Hz non-blocking polling, 4-tap bit-shift FIR filter, hysteresis |
| **FAN CHENHAO** | `24063161` | `feat/pwm-servo` | `actuator_pwm.c/.h` | TIM3_CH1 50 Hz PWM (`PA6`) for SG90 360° servo, breadboard wiring & full schematics |
| **NARMATHAA A/P SELVAKUMARAN** | `24004481` | `feat/fsm-exti` | `fsm_core.c/.h`, `exti_safety.c/.h` | 5-state Deterministic FSM, EXTI13 (`PC13`) `<1 µs` E-Stop ISR, `volatile` & PRIMASK safety |

## Hardware Pin Assignment (Verified against UM2581)

| Peripheral | MCU Pin | Mode / Configuration | Notes |
| :--- | :--- | :--- | :--- |
| 10k Potentiometer / LM35 | `PA3` | `ADC1_IN8` (12-bit Single-Ended) | 10 Hz non-blocking sampling, 4-sample FIR (`>> 2`) |
| TowerPro SG90 360° Servo | `PA6` | `TIM3_CH1` (50 Hz / 20 ms PWM) | `1.50 ms` Stop, `1.65 ms` 40%, `2.00 ms` 100% |
| Emergency Stop Button | `PC13` | `EXTI13` + NVIC (Highest Priority) | Instant `<1 µs` PWM halt to `1.50 ms` |
| ST-LINK VCP Console | `PG7` / `PG8` | `LPUART1` (115200 8N1, AF8) | **Dr. Tey approved** (UM2581 default VCP via SB127/SB129; enables `VDDIO2`) |
| Active Buzzer (Item 5) | `PB3` | `GPIO_Output` (2N2222 driver) | Silent / 2s chirp (Warning) / 5 Hz siren (Critical) |
| Onboard Status LEDs | `PC7` / `PB7` / `PA9` | `GPIO_Output` (Active-High) | Green Normal, Blue 2 Hz Warn, Red 5 Hz Crit, R/B 4 Hz Fault |

## 5-State Deterministic FSM

![FSM Transition Diagram](docs/fsm_diagram.png)

## Engineering & Git Rules
1. **Strict Ban on `HAL_Delay()`**: Every periodic event must use non-blocking `HAL_GetTick()` unsigned delta subtraction `(now - prev) >= INTERVAL`.
2. **Feature Branch Workflow**: Never push directly to `main`. Commit weekly on your own feature branch (`feat/...`) and open a Pull Request.
3. **Serial Format (PuTTY / TeraTerm @ 115200 8N1)**:
   - Outgoing (every 500 ms + on state transition): `[TIME_MS, STATE, GAS_PPM, FAN_SPEED_PCT, FAULT_FLAG]\r\n`
   - Incoming command to clear `STATE_EMERGENCY_FAULT`: `RESET\r\n`
