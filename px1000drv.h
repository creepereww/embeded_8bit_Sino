/******************************************************************************

             Copyright (C), 2019-2029, LINKIOT Co., Ltd.

 ******************************************************************************
  File Name     : px2000drv.h
  Version       : Initial Draft
  Author        : zgc
  Created       : 2022/3/12
  Last Modified :
  Description   : px2000drv.c header file
  Function List :
  History       :
  1.Date        : 2022/3/12
    Author      : zgc
    Modification: Created file

******************************************************************************/

#ifndef __PX2000_DRV_H__
#define __PX2000_DRV_H__

#include "timer.h"
#include "i2c.h"

//pb10-scl;pb11-sda

#define PX2000_ADDR     (0x27)
//#define AEN_PAUSE() HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_1)//10USÂö³åÊä³ö
//#define AEN_PAUSE() __HAL_TIM_ENABLE(&htim8);HAL_TIM_OnePulse_Start(&htim8, TIM_CHANNEL_1)//10USÂö³åÊä³ö

//void px2000_read_reg(uint8_t addr, uint8_t pdata);
uint8_t px2000_read_reg(uint8_t addr);
void px2000_write_reg(uint8_t addr, uint8_t pdata);
//void px2000_reset(void);
//void px2000_read_reg(uint8_t addr, uint8_t *pdata, uint8_t len);
//void px2000_write_reg_bit(uint8_t addr, uint8_t data, uint8_t mask);
//void px2000_write_reg(uint8_t addr, uint8_t *pdata, uint8_t len);
#endif
