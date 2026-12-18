#ifndef __ADC_DRV_H
#define __ADC_DRV_H

#include <stdint.h>
#include "py32f0xx_hal.h"

#define ADC_CHANNEL_HEAT    ADC_CHANNEL_4
#define ADC_CHANNEL_VCC     ADC_CHANNEL_VREFINT

extern ADC_HandleTypeDef             hadc;

//烟弹检测后，需要重新配置ADC，才能再次启动ADC
void APP_ADCConfig(void);
uint32_t APP_ADCConvert(uint32_t Channel);

float GetVBat(void);
void GetResValue(void);
uint8_t calcBatPersent(void);
void calcBatNoColor(void);
#endif


