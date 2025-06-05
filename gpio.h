#ifndef __GPIO_DRV_H
#define __GPIO_DRV_H

#include "py32f0xx_hal.h"

void ConfigureEXTI(void);
void GpioInit(void);

void ledGPIOInit(void);
void stopmodeIO(void);
void stopledIO(void);
#endif


