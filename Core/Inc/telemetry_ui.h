/**
 ******************************************************************************
 * @file    telemetry_ui.h
 * @author  MA RUJIE (22075462) - Group 1 Team Leader
 * @brief   Public interface for LPUART1 real-time ASCII telemetry, remote CLI
 *          'RESET\r\n' command parser, and non-blocking LED/Buzzer feedback.
 ******************************************************************************
 */

#ifndef TELEMETRY_UI_H
#define TELEMETRY_UI_H

#include "system_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  Initializes LEDs (PC7/PB7/PA9), Active Buzzer (PB3), and LPUART1
 *         (PG7/PG8 @ 115200 8N1 with VDDIO2 enabled + RX interrupt active).
 */
void TelemetryUI_Init(void);

/**
 * @brief  Non-blocking periodic update function called every superloop pass.
 *         Drives LED blinking, buzzer patterns, and 500 ms ASCII telemetry
 *         strictly using HAL_GetTick() delta timing (ZERO HAL_Delay calls).
 * @param  data  Pointer to current system snapshot (state, gas, fan, fault).
 */
void TelemetryUI_Update(const SystemTelemetry_t *data);

/**
 * @brief  Immediately sends an urgent ASCII status packet (non-blocking IT).
 *         Useful on state transitions or critical/emergency alerts.
 * @param  data  Pointer to current system snapshot.
 */
void TelemetryUI_SendImmediate(const SystemTelemetry_t *data);

/**
 * @brief  Atomically checks and clears the pending UART 'RESET\r\n' flag.
 * @retval 1U if a valid RESET command was received since last check, else 0U.
 */
uint8_t TelemetryUI_ConsumeResetCommand(void);

/**
 * @brief  Converts a SystemState_t enum to a human-readable ASCII string.
 */
const char *TelemetryUI_StateToString(SystemState_t state);

/**
 * @brief  Call from LPUART1_IRQHandler() in stm32l5xx_it.c (or let the weak
 *         handler inside telemetry_ui.c handle it automatically).
 */
void TelemetryUI_IRQHandler(void);

#ifdef __cplusplus
}
#endif

#endif /* TELEMETRY_UI_H */
