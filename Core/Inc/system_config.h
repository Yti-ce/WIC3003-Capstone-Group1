/**
 ******************************************************************************
 * @file    system_config.h
 * @author  MA RUJIE (22075462) - Group 1 Team Leader
 * @brief   Master shared architecture contract for WIC3003 Capstone Option 1:
 *          Smart Industrial Environmental & Thermal Safety Node
 *          Target Board: ST NUCLEO-L552ZE-Q (Arm Cortex-M33, 4 MHz MSI)
 *
 * @note    MANDATORY RULE: ZERO HAL_Delay() calls in operational code.
 *          All timing intervals below are used with non-blocking HAL_GetTick()
 *          unsigned delta subtraction: ((now - prev_ms) >= INTERVAL_MS).
 *
 * @note    VCP Hardware Note (UM2581):
 *          LPUART1 (PG7 TX / PG8 RX @ 115200 8N1) is used for ST-LINK VCP
 *          telemetry & CLI (officially approved by Dr. Tey; avoids solder
 *          bridge changes on SB124/SB126/SB127/SB129).
 ******************************************************************************
 */

#ifndef SYSTEM_CONFIG_H
#define SYSTEM_CONFIG_H

#include <stdint.h>
#include "stm32l5xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * 1. HARDWARE PIN ASSIGNMENTS (NUCLEO-L552ZE-Q / MB1361C)
 * ========================================================================== */

/* --- Status LEDs (Onboard, Active-High) [Owner: MA RUJIE] --- */
#define LED_GREEN_PORT              GPIOC
#define LED_GREEN_PIN               GPIO_PIN_7      /* LD1: STATE_NORMAL      */

#define LED_BLUE_PORT               GPIOB
#define LED_BLUE_PIN                GPIO_PIN_7      /* LD2: WARNING / FAULT   */

#define LED_RED_PORT                GPIOA
#define LED_RED_PIN                 GPIO_PIN_9      /* LD3: CRITICAL / FAULT  */

/* --- Active Buzzer (Item 5, via 2N2222 driver) [Owner: MA RUJIE] --- */
#define BUZZER_PORT                 GPIOB
#define BUZZER_PIN                  GPIO_PIN_3      /* PB3: Active-High drive */

/* --- ST-LINK Virtual COM Port (LPUART1, AF8) [Owner: MA RUJIE] --- */
#define TELEMETRY_UART_PORT         GPIOG
#define TELEMETRY_TX_PIN            GPIO_PIN_7      /* LPUART1_TX (AF8)       */
#define TELEMETRY_RX_PIN            GPIO_PIN_8      /* LPUART1_RX (AF8)       */
#define TELEMETRY_BAUDRATE          115200U

/* --- Analog Gas/Temp Emulator (ADC1) [Owner: LIU CHENZE] --- */
#define SENSOR_ADC_PORT             GPIOA
#define SENSOR_ADC_PIN              GPIO_PIN_3      /* PA3 -> ADC1_IN8        */

/* --- Exhaust Fan SG90 360-deg Servo (TIM3_CH1) [Owner: FAN CHENHAO] --- */
#define FAN_PWM_PORT                GPIOA
#define FAN_PWM_PIN                 GPIO_PIN_6      /* PA6 -> TIM3_CH1 (AF2)  */

/* --- Emergency Stop Button (EXTI13) [Owner: NARMATHAA] --- */
#define ESTOP_BTN_PORT              GPIOC
#define ESTOP_BTN_PIN               GPIO_PIN_13     /* PC13 -> Onboard B1     */

/* ============================================================================
 * 2. NON-BLOCKING TIMING CONSTANTS (ALL TUNABLE FOR WEEK 14 LIVE VIVA!)
 *    Tip: Half-period (ms) = 1000 / (2 * Frequency_Hz)
 * ========================================================================== */

/* --- Telemetry & Sensing Intervals [ms] --- */
#define TELEMETRY_INTERVAL_MS       500U    /* UART frame every 500 ms (2 Hz) */
#define ADC_SAMPLE_INTERVAL_MS      100U    /* ADC sampling @ 10 Hz           */
#define INIT_SELF_TEST_MS           1000U   /* STATE_INIT low-speed fan test  */

/* --- LED Blink Half-Periods [ms] (toggle every half-period) --- */
#define LED_WARN_HALF_PERIOD_MS     250U    /* 2 Hz blink  (500 ms period)    */
#define LED_CRIT_HALF_PERIOD_MS     100U    /* 5 Hz blink  (200 ms period)    */
#define LED_FAULT_HALF_PERIOD_MS    125U    /* 4 Hz alt    (250 ms period)    */

/* --- Active Buzzer Timing [ms] --- */
#define BUZZER_WARN_PERIOD_MS       2000U   /* Warning: chirp every 2000 ms   */
#define BUZZER_WARN_CHIRP_ON_MS     100U    /* Warning: short 100 ms chirp    */
#define BUZZER_CRIT_HALF_PERIOD_MS  100U    /* Critical: 5 Hz continuous siren*/

/* --- EXTI Debounce Window [ms] --- */
#define ESTOP_DEBOUNCE_MS           50U

/* ============================================================================
 * 3. SAFETY THRESHOLDS & PWM CALIBRATION CONSTANTS
 * ========================================================================== */

/* --- Gas Concentration Thresholds [ppm] (0..500 ppm <-> 0..3.3 V) --- */
#define GAS_MAX_PPM                 500U
#define GAS_WARN_ENTER_PPM          150U    /* >= 150 ppm -> STATE_WARNING    */
#define GAS_WARN_EXIT_PPM           120U    /* <  120 ppm -> STATE_NORMAL     */
#define GAS_CRIT_ENTER_PPM          350U    /* >  350 ppm -> STATE_CRITICAL   */

/* --- SG90 360-deg Continuous Servo Pulse Widths [microseconds] --- */
#define FAN_PWM_PERIOD_US           20000U  /* 50 Hz (20.0 ms period)         */
#define FAN_PULSE_STOP_US           1500U   /* 1.50 ms -> 0%   (STOP)         */
#define FAN_PULSE_WARN_US           1650U   /* 1.65 ms -> 40%  (Warning)      */
#define FAN_PULSE_CRIT_US           2000U   /* 2.00 ms -> 100% (Critical)     */

#define FAN_SPEED_PCT_STOP          0U
#define FAN_SPEED_PCT_WARN          40U
#define FAN_SPEED_PCT_CRIT          100U

/* --- FIR Moving Average Filter (Power-of-Two Bit-Shift) --- */
#define ADC_FIR_SHIFT               2U                      /* 2^2 = 4 taps   */
#define ADC_FIR_TAPS                (1U << ADC_FIR_SHIFT)   /* 4 samples      */

/* ============================================================================
 * 4. DETERMINISTIC 5-STATE FSM ENUM & SHARED SYSTEM SNAPSHOT
 * ========================================================================== */

typedef enum {
    STATE_INIT = 0,             /* Power-on self-test (1s fan spin)           */
    STATE_NORMAL,               /* Safe zone (< 150 ppm / < 120 ppm hyst.)    */
    STATE_WARNING,              /* Elevated zone (150 - 350 ppm)              */
    STATE_CRITICAL,             /* Hazardous zone (> 350 ppm)                 */
    STATE_EMERGENCY_FAULT       /* EXTI13 E-Stop lock; cleared by RESET\r\n   */
} SystemState_t;

/**
 * @brief Unified telemetry & control snapshot passed between modules.
 */
typedef struct {
    SystemState_t state;            /* Active FSM state                       */
    uint16_t      gas_ppm;          /* Filtered gas reading in ppm (0..500)   */
    uint8_t       fan_speed_pct;    /* Commanded exhaust speed (0 / 40 / 100) */
    uint8_t       fault_flag;       /* 1 = Emergency Fault active, 0 = OK     */
} SystemTelemetry_t;

#ifdef __cplusplus
}
#endif

#endif /* SYSTEM_CONFIG_H */
