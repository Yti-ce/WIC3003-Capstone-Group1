/**
 ******************************************************************************
 * @file    sensor_adc.h
 * @author  LIU CHENZE - Analog Sensing & DSP Filtering Lead
 * @brief   Interface contract for 12-bit SAR ADC1 (PA3) + 4-sample FIR filter.
 *          Owner implements sensor_adc.c on branch feat/adc-fir.
 ******************************************************************************
 */

#ifndef SENSOR_ADC_H
#define SENSOR_ADC_H

#include "system_config.h"

void     SensorADC_Init(void);
void     SensorADC_Update(void);          /* 10 Hz non-blocking HAL_GetTick() */
uint16_t SensorADC_GetRawFiltered(void);  /* 4-sample bit-shift FIR (0..4095) */
uint16_t SensorADC_GetGasPPM(void);       /* Scaled engineering unit (0..500) */

#endif /* SENSOR_ADC_H */
