
#ifndef _Define_
#define _Define_

#include "mc32-common.h"
#include "MC9989.h"

// #define LED_BLUE_ON       P01D=1
// #define LED_BLUE_OFF      P01D=0

#define POWER_PERSENT_MAX     99
#define POWER_PERSENT_MIN      1



#define u8  unsigned char
#define u16 unsigned int
#define u32 unsigned long int
#define uint8_t  unsigned char
#define uint16_t unsigned int
#define uint32_t unsigned long int


#define DEF_SET_BIT0                0x01
#define DEF_SET_BIT1                0x02
#define DEF_SET_BIT2                0x04
#define DEF_SET_BIT3                0x08
#define DEF_SET_BIT4                0x10
#define DEF_SET_BIT5                0x20
#define DEF_SET_BIT6                0x40
#define DEF_SET_BIT7                0x80

#define DEF_CLR_BIT0                0xFE
#define DEF_CLR_BIT1                0xFD
#define DEF_CLR_BIT2                0xFB
#define DEF_CLR_BIT3                0xF7
#define DEF_CLR_BIT4                0xEF
#define DEF_CLR_BIT5                0xDF
#define DEF_CLR_BIT6                0xBF
#define DEF_CLR_BIT7                0x7F

#define ENABLE                  1
#define DISABLE                 0

#define FAIL                    1
#define PASS                    0

#define Clr                     0
#define Set                     1

#define OPEN                    0
#define CLOSE                   1

#define UP                      1
#define DOWN                    0

#define LIGHTNING       DEF_SET_BIT1   	//闪电
#define PERSENT         DEF_SET_BIT0   	//%

/**********引脚定义***********/

// #define KEY_PX1K                      P20D 
#define KEY_MI                           P23D
#define KEY_MI_INT_ENABLE                P23KE = 1
// #define PX1000_OUTPUT_INT_ENABLE      P20KE = 1
// #define PX1000_OUTPUT_INT_DISABLE     P20KE = 0



// #define USB_IN                               P21D
// #define USB_INT_ENABLE               P21KE = 1
// #define USB_INT_DISABLE              P21KE = 0

//---------------------------------------------------------------------------
#define      MODE_NONE                      19
#define      MODE_ABNORMAL                  20
#define      MODE_SMOKE                     1
#define      MODE_HEATE_END                 2
#define      MODE_HEATE_POWER_LOW           3
#define      MODE_HEATE_SHORT_CIRCUIT       4
#define      MODE_HEATE_OIL_SPILL           5
#define      MODE_HEATE_OVER_CURRENT        6
#define      MODE_HEATE_OVER_HEAT           7
#define      MODE_HEATE_OVER_TIME           8
#define      MODE_CHARGE_IN                 9
#define      MODE_CHARGE_OUT                10
#define      MODE_CHARGE_ING                11
#define      MODE_CHARGE_FULL               12
#define      MODE_CARTRIDGE_IN 	   	        13
#define	   	 MODE_CARTRIDGE_OUT	   	   	   	14
#define      MODE_KEY   	   	   	   	   	15
#define      MODE_NO_CARTRIDGE 	   	   	   	16

//#define      	   	_SinoDIV_  	   	   	   	
//#define  	   	   	_SinoMUL_  	   	   	   	
#endif