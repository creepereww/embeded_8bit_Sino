#ifndef __SEG_DRV_H
#define __SEG_DRV_H

#include "py32f0xx_hal.h"

// #define LCD_SDA_PIN     		GPIO_PIN_0 
// #define LCD_SDA_PORT     		GPIOB 

// #define LCD_SCL_PIN      		GPIO_PIN_1
// #define LCD_SCL_PORT      		GPIOA


// #define LCD_RES_PIN      		GPIO_PIN_6 
// #define LCD_RES_PORT     		GPIOA 

// #define LCD_LDO_PIN      		GPIO_PIN_3 
// #define LCD_LDO_PORT     		GPIOA 

// #define LCD_LDO_ON()  HAL_GPIO_WritePin(LCD_LDO_PORT, LCD_LDO_PIN, GPIO_PIN_SET)
// #define LCD_LDO_OFF() HAL_GPIO_WritePin(LCD_LDO_PORT, LCD_LDO_PIN, GPIO_PIN_RESET)

// #define LCD_SDA_H()  HAL_GPIO_WritePin(LCD_SDA_PORT, LCD_SDA_PIN, GPIO_PIN_SET)
// #define LCD_SDA_L() HAL_GPIO_WritePin(LCD_SDA_PORT, LCD_SDA_PIN, GPIO_PIN_RESET)

// #define LCD_SCL_H()  HAL_GPIO_WritePin(LCD_SCL_PORT, LCD_SCL_PIN, GPIO_PIN_SET)
// #define LCD_SCL_L() HAL_GPIO_WritePin(LCD_SCL_PORT, LCD_SCL_PIN, GPIO_PIN_RESET)

// #define LCD_CS_H()  HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_SET)
// #define LCD_CS_L() HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_RESET)

// #define LCD_RES_H()  HAL_GPIO_WritePin(LCD_RES_PORT, LCD_RES_PIN, GPIO_PIN_SET)
// #define LCD_RES_L() HAL_GPIO_WritePin(LCD_RES_PORT, LCD_RES_PIN, GPIO_PIN_RESET)





/*************变量外部声明*********************************/
extern uint8_t Dis_SEGData1;  
extern uint8_t Dis_SEGData2;// 电量数码管两位COM数据+闪电(最后一位)
extern uint8_t Dis_SEGData3;  
extern uint8_t Dis_SEGData4;  // 油量数码管两位COM数据+油滴(最后一位)
extern uint8_t Dis_SEGData5;  // 中间灯带
extern uint8_t Dis_SEGData6;   //上下灯带
extern uint8_t Dis_SEGData7;   //功率123+中间V

extern uint8_t SEG_Cnt;//轮巡扫描
extern const uint8_t Codedisplay[11];
extern const uint8_t CodeOildisplay[4];

void DisplayScanService(void);
void led_gpio_init(GPIO_TypeDef  *port, uint16_t pin);
#endif
