#ifndef __SEG_H
#define __SEG_H

#include "py32f0xx_hal.h"

extern uint16_t ledcount_200us;
extern uint16_t shockcount;
extern uint8_t ledrefreshflag;
extern  uint8_t power_persent1;
extern  uint8_t power_persent10;
extern uint8_t oil_persent1;
 extern uint8_t oil_persent10;
extern uint8_t power_mode; 
extern uint16_t shockcount;

extern uint16_t duty1;
extern uint16_t duty2;
extern uint16_t i1;
extern uint16_t i2;
extern uint8_t j1;
extern uint8_t j2;
extern uint8_t led_delay;
extern uint8_t num6;

void LCD_OFF(void);
void led_powerup(void);
void led_smoke(void);
void LCD_ON_REAL(void);
void lcddisplay(uint8_t seg1, uint8_t seg2, uint8_t seg3, uint8_t seg4, uint8_t seg5, uint8_t seg6, uint8_t seg7);
void led_lowpower(void);
void led_shortcircuit(void);
void led_opencircuit(void);
void chargingBlink(void);
void shock_times(uint16_t times);

#endif

