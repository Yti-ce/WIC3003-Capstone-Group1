/**
 ******************************************************************************
 * @file    actuator_pwm.h
 * @author  FAN CHENHAO (24063161) - Actuation, PWM & Hardware Circuit Lead
 * @brief   Interface contract for TIM3_CH1 (PA6) 50 Hz PWM SG90 360-deg Servo.
 *          Owner implements actuator_pwm.c on branch feat/pwm-servo.
 ******************************************************************************
 */

#ifndef ACTUATOR_PWM_H
#define ACTUATOR_PWM_H

#include "system_config.h"

void    ActuatorPWM_Init(void);
void    ActuatorPWM_SetPulseUs(uint16_t pulse_us); /* 1500 / 1650 / 2000 us  */
void    ActuatorPWM_SetSpeedPct(uint8_t pct);      /* 0 / 40 / 100 %         */
void    ActuatorPWM_EmergencyStop(void);           /* ISR-safe <1 us halt    */
uint8_t ActuatorPWM_GetSpeedPct(void);

#endif /* ACTUATOR_PWM_H */
