/**
 ******************************************************************************
 * @file    telemetry_ui.c
 * @author  MA RUJIE (22075462) - Group 1 Team Leader
 * @brief   Non-blocking Status LEDs (PC7/PB7/PA9) & Active Buzzer (PB3) driver
 *          plus LPUART1 Telemetry/CLI interface for Option 1 Safety Node.
 *
 *          ARCHITECTURAL GUARANTEES:
 *          1. ZERO HAL_Delay() or busy-wait loops anywhere in this module.
 *          2. All LED blinking and buzzer timing strictly use rollover-safe
 *             HAL_GetTick() unsigned delta subtraction: (now - prev) >= PERIOD.
 ******************************************************************************
 */

#include "telemetry_ui.h"
#include <stddef.h>

/* ============================================================================
 * PRIVATE STATE VARIABLES
 * ========================================================================== */

/* Non-blocking HAL_GetTick() timestamps */
static uint32_t      s_last_led_ms     = 0U;
static uint32_t      s_last_buzzer_ms  = 0U;
static uint8_t       s_fault_led_phase = 0U;
static SystemState_t s_prev_state      = STATE_INIT;

/* ============================================================================
 * PRIVATE HELPER PROTOTYPES
 * ========================================================================== */

static void TelemetryUI_InitGPIO(void);
static void TelemetryUI_AllOutputsOff(void);
static void TelemetryUI_UpdateLEDs(SystemState_t state, uint32_t now_ms);
static void TelemetryUI_UpdateBuzzer(SystemState_t state, uint32_t now_ms);

/* ============================================================================
 * PUBLIC API IMPLEMENTATION
 * ========================================================================== */

void TelemetryUI_Init(void)
{
    TelemetryUI_InitGPIO();
    TelemetryUI_AllOutputsOff();

    uint32_t now     = HAL_GetTick();
    s_last_led_ms    = now;
    s_last_buzzer_ms = now;
    s_prev_state     = STATE_INIT;

    /* TODO: Initialize LPUART1 (PG7/PG8 @ 115200 8N1, VDDIO2) & RX IT */
}

void TelemetryUI_Update(const SystemTelemetry_t *data)
{
    if (data == NULL)
    {
        return;
    }

    uint32_t now_ms = HAL_GetTick();

    /* Reset indicator phases cleanly whenever the FSM changes state */
    if (data->state != s_prev_state)
    {
        TelemetryUI_AllOutputsOff();
        s_last_led_ms     = now_ms;
        s_last_buzzer_ms  = now_ms;
        s_fault_led_phase = 0U;
        s_prev_state      = data->state;
    }

    /* 1. Drive non-blocking LED indicators (PC7 / PB7 / PA9) */
    TelemetryUI_UpdateLEDs(data->state, now_ms);

    /* 2. Drive non-blocking Active Buzzer patterns (PB3) */
    TelemetryUI_UpdateBuzzer(data->state, now_ms);

    /* TODO: Add non-blocking 500 ms LPUART1 ASCII telemetry transmission */
}

void TelemetryUI_SendImmediate(const SystemTelemetry_t *data)
{
    /* TODO: Trigger immediate non-blocking LPUART1 status packet */
    (void)data;
}

uint8_t TelemetryUI_ConsumeResetCommand(void)
{
    /* TODO: Atomically read & clear volatile LPUART1 RESET command flag */
    return 0U;
}

const char *TelemetryUI_StateToString(SystemState_t state)
{
    switch (state)
    {
        case STATE_INIT:            return "INIT";
        case STATE_NORMAL:          return "NORMAL";
        case STATE_WARNING:         return "WARNING";
        case STATE_CRITICAL:        return "CRITICAL";
        case STATE_EMERGENCY_FAULT: return "EMERGENCY_FAULT";
        default:                    return "UNKNOWN";
    }
}

void TelemetryUI_IRQHandler(void)
{
    /* TODO: Forward to HAL_UART_IRQHandler(&s_hlpuart1) */
}

/* ============================================================================
 * PRIVATE HELPER IMPLEMENTATIONS
 * ========================================================================== */

static void TelemetryUI_InitGPIO(void)
{
    GPIO_InitTypeDef gpio = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    /* Push-pull outputs for onboard LEDs and external Active Buzzer */
    gpio.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio.Pull  = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;

    /* Green LED: PC7 (LD1) */
    gpio.Pin = LED_GREEN_PIN;
    HAL_GPIO_Init(LED_GREEN_PORT, &gpio);

    /* Blue LED (PB7 / LD2) + Active Buzzer (PB3) */
    gpio.Pin = LED_BLUE_PIN | BUZZER_PIN;
    HAL_GPIO_Init(LED_BLUE_PORT, &gpio);

    /* Red LED: PA9 (LD3) */
    gpio.Pin = LED_RED_PIN;
    HAL_GPIO_Init(LED_RED_PORT, &gpio);
}

static void TelemetryUI_AllOutputsOff(void)
{
    HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_BLUE_PORT,  LED_BLUE_PIN,  GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_RED_PORT,   LED_RED_PIN,   GPIO_PIN_RESET);
    HAL_GPIO_WritePin(BUZZER_PORT,    BUZZER_PIN,    GPIO_PIN_RESET);
}

static void TelemetryUI_UpdateLEDs(SystemState_t state, uint32_t now_ms)
{
    switch (state)
    {
        case STATE_INIT:
            /* Power-on self-test: all 3 LEDs solid ON during 1s POST */
            HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, GPIO_PIN_SET);
            HAL_GPIO_WritePin(LED_BLUE_PORT,  LED_BLUE_PIN,  GPIO_PIN_SET);
            HAL_GPIO_WritePin(LED_RED_PORT,   LED_RED_PIN,   GPIO_PIN_SET);
            break;

        case STATE_NORMAL:
            /* Green PC7 solid ON; Blue and Red OFF */
            HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, GPIO_PIN_SET);
            HAL_GPIO_WritePin(LED_BLUE_PORT,  LED_BLUE_PIN,  GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LED_RED_PORT,   LED_RED_PIN,   GPIO_PIN_RESET);
            break;

        case STATE_WARNING:
            /* Blue PB7 flashes @ 2 Hz (toggle every 250 ms) */
            HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LED_RED_PORT,   LED_RED_PIN,   GPIO_PIN_RESET);
            if ((now_ms - s_last_led_ms) >= LED_WARN_HALF_PERIOD_MS)
            {
                s_last_led_ms = now_ms;
                HAL_GPIO_TogglePin(LED_BLUE_PORT, LED_BLUE_PIN);
            }
            break;

        case STATE_CRITICAL:
            /* Red PA9 flashes @ 5 Hz (toggle every 100 ms) */
            HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LED_BLUE_PORT,  LED_BLUE_PIN,  GPIO_PIN_RESET);
            if ((now_ms - s_last_led_ms) >= LED_CRIT_HALF_PERIOD_MS)
            {
                s_last_led_ms = now_ms;
                HAL_GPIO_TogglePin(LED_RED_PORT, LED_RED_PIN);
            }
            break;

        case STATE_EMERGENCY_FAULT:
            /* Red PA9 & Blue PB7 toggle alternately @ 4 Hz (every 125 ms) */
            HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, GPIO_PIN_RESET);
            if ((now_ms - s_last_led_ms) >= LED_FAULT_HALF_PERIOD_MS)
            {
                s_last_led_ms     = now_ms;
                s_fault_led_phase = (uint8_t)(!s_fault_led_phase);
                HAL_GPIO_WritePin(LED_RED_PORT,  LED_RED_PIN,
                                  s_fault_led_phase ? GPIO_PIN_SET : GPIO_PIN_RESET);
                HAL_GPIO_WritePin(LED_BLUE_PORT, LED_BLUE_PIN,
                                  s_fault_led_phase ? GPIO_PIN_RESET : GPIO_PIN_SET);
            }
            break;

        default:
            TelemetryUI_AllOutputsOff();
            break;
    }
}

static void TelemetryUI_UpdateBuzzer(SystemState_t state, uint32_t now_ms)
{
    switch (state)
    {
        case STATE_WARNING:
        {
            /* Short 100 ms chirp once every 2000 ms (non-blocking window) */
            uint32_t elapsed = now_ms - s_last_buzzer_ms;
            if (elapsed >= BUZZER_WARN_PERIOD_MS)
            {
                s_last_buzzer_ms = now_ms;
                elapsed          = 0U;
            }
            HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN,
                              (elapsed < BUZZER_WARN_CHIRP_ON_MS) ? GPIO_PIN_SET : GPIO_PIN_RESET);
            break;
        }

        case STATE_CRITICAL:
            /* Continuous 5 Hz siren (toggle every 100 ms) */
            if ((now_ms - s_last_buzzer_ms) >= BUZZER_CRIT_HALF_PERIOD_MS)
            {
                s_last_buzzer_ms = now_ms;
                HAL_GPIO_TogglePin(BUZZER_PORT, BUZZER_PIN);
            }
            break;

        case STATE_INIT:
        case STATE_NORMAL:
        case STATE_EMERGENCY_FAULT:
        default:
            /* Silent in Init, Normal, and Emergency Fault safe-lock */
            HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
            break;
    }
}
