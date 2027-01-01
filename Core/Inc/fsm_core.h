/**
 ******************************************************************************
 * @file    fsm_core.h
 * @author  NARMATHAA A/P SELVAKUMARAN (24004481) - FSM & Safety Interlock Lead
 * @brief   Interface contract for 5-state Deterministic Finite State Machine.
 *          Owner implements fsm_core.c on branch feat/fsm-exti.
 ******************************************************************************
 */

#ifndef FSM_CORE_H
#define FSM_CORE_H

#include "system_config.h"

void          FSM_Init(void);
void          FSM_Update(void);
SystemState_t FSM_GetState(void);
void          FSM_GetTelemetrySnapshot(SystemTelemetry_t *out);

#endif /* FSM_CORE_H */
