/**
 ******************************************************************************
 * @file    exti_safety.h
 * @author  NARMATHAA A/P SELVAKUMARAN (24004481) - FSM & Safety Interlock Lead
 * @brief   Interface contract for EXTI13 (PC13) Emergency Stop & atomic guards.
 *          Owner implements exti_safety.c on branch feat/fsm-exti.
 ******************************************************************************
 */

#ifndef EXTI_SAFETY_H
#define EXTI_SAFETY_H

#include "system_config.h"

void    ExtiSafety_Init(void);
uint8_t ExtiSafety_IsFaultLatched(void);   /* Atomic read of volatile flag */
void    ExtiSafety_ClearFault(void);       /* Atomic clear on UART RESET   */

#endif /* EXTI_SAFETY_H */
