/* USER CODE BEGIN Header */

/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MYDEFINE_H
#define __MYDEFINE_H

#include "stdint.h"


#ifdef __cplusplus
extern "C" {
#endif

#define GetUsbState() HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5)//1 USB in; 0 USB out
// #define GetChargeState() HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2)//1 无充电或者充电满; 0 充电中
#define GetKeyState() HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2)//1 按下; 0 松开
#define GetHeatState() HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_3)//1 烟弹不在位; 0 烟弹在位
#define GetSmokeState() HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_4)//1 吸烟中; 0 吸烟结束

#define White_LED_ON() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);//白灯开
#define White_LED_OFF() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);//白灯关


/* --- 显示I/O定义------------------------?**/
#define  P_SMG_PIN1    GPIO_PIN_0  //
#define  P_SMG_PIN1_PORT   GPIOC
#define  P_SMG_PIN2    GPIO_PIN_6  //
#define  P_SMG_PIN2_PORT   GPIOA
#define  P_SMG_PIN3    GPIO_PIN_5  //
#define  P_SMG_PIN3_PORT   GPIOA
#define  P_SMG_PIN4    GPIO_PIN_4  //
#define  P_SMG_PIN4_PORT   GPIOA
#define  P_SMG_PIN5    GPIO_PIN_3  //
#define  P_SMG_PIN5_PORT   GPIOA
#define  P_SMG_PIN6    GPIO_PIN_1  //
#define  P_SMG_PIN6_PORT   GPIOB
#define  P_SMG_PIN7    GPIO_PIN_0  //
#define  P_SMG_PIN7_PORT   GPIOB
#define  P_SMG_PIN8    GPIO_PIN_0  //
#define  P_SMG_PIN8_PORT   GPIOA

#define P_SMG_PIN1_H()  HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_SET)
#define P_SMG_PIN1_L() HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_RESET)
#define P_SMG_PIN2_H()  HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_SET)
#define P_SMG_PIN2_L() HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_RESET)
#define P_SMG_PIN3_H()  HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_SET)
#define P_SMG_PIN3_L() HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_RESET)
#define P_SMG_PIN4_H()  HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_SET)
#define P_SMG_PIN4_L() HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_RESET)
#define P_SMG_PIN5_H()  HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_SET)
#define P_SMG_PIN5_L() HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_RESET)
#define P_SMG_PIN6_H()  HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_SET)
#define P_SMG_PIN6_L() HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_RESET)
#define P_SMG_PIN7_H()  HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_SET)
#define P_SMG_PIN7_L() HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_RESET)
#define P_SMG_PIN8_H()  HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_SET)
#define P_SMG_PIN8_L() HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_RESET)



// #define CHG_ENABLE() HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_RESET);//允许充电
// #define CHG_DISABLE() HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_SET);//禁止充电

//高电平：关闭PMOS管；低电平：打开PMOS管，检测加热丝阻值；默认关闭PMOS关；烟弹插入时，需要检测阻值，则打开一次
// #define HEAT_RES_DETECT_ENABLE() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);//加热丝阻值检测电源开
// #define HEAT_RES_DETECT_DISABLE() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);//加热丝阻值检测电源关

typedef struct
{
    //uint32_t timer1ms;              //1ms定时
	uint16_t timer1ms;              //1ms定时
    uint16_t sleeptime1ms;
    uint16_t breathtime1ms;
    uint16_t shockcount1ms;
    uint16_t smoketime1ms;          //吸烟时间ms，用于计算电量
    uint16_t chargetime1ms;         //充电时间ms，用于计算电量
    uint16_t batchargeshocktime;    //充电时电量滚动显示计数
    uint16_t once_smoketime;        //单次吸烟时间，超过10s报超时
    uint8_t workmode;               //工作模式
    uint8_t last_workmode;
    uint8_t keysmokemode;               //按键长按吸烟模式
    
    //uint8_t smoke_state;            //吸烟状态，0未吸烟，1吸烟
    uint8_t last_smoke_state;       //咪头状态的历史记录；
    uint8_t heat_inout_state;       //加热丝在位状态，0不在位，1在位
    uint8_t last_heat_inout_state;  //上次加热丝在位状态，0不在位，1在位
    uint8_t usb_state;              //0未插入充电器状态，1插入充电器状态
    uint8_t last_usb_state;         //0未插入充电器状态，1插入充电器状态
    uint8_t charge_state;           //0未充电，1充电中
    uint8_t keyFlag;
    uint8_t keyValue;               //按键按下次数
    uint16_t keyDownTime;           //按下时间
    uint16_t keyUpTime;             //弹起时间
    

    uint8_t batPersent;             //电池电量百分比
    uint8_t batColor;               //根据电池电量计算的颜色
    uint8_t batNomber;              //电池格数，4格
    uint8_t PausePersent;           //计算的加热占空比
    float vBAT;                     //电池电压
    float resValue;                 //烟弹阻值
    float setPower;                 //设定的功率值
    //float lastsetPower;             //设定的功率值
    float MaxsetPower;              //设定的最大功率值
    //uint32_t smokeNo;               //吸烟口数
	uint16_t smokeNo;               //吸烟口数
    uint8_t smokeBreathMode;        //吸烟闪灯模式
    uint8_t lock_state;             //锁定状态0未锁定，1锁定
	uint8_t power_on_off_state;     //POWER ON/OFF状态；0,power_on,1,power_off;
    uint8_t setpowermode;           //1设置功率，0无
    uint8_t shockflag;
}SYS_STATE;

// typedef enum
// {
//     KEY_NONE,
//     KEY_1,
//     KEY_2,
//     KEY_3,
//     KEY_4,
//     KEY_5,
//     KEY_6,
//     KEY_7,
//     KEY_LONG
// }eKEY_VALUE;

typedef enum
{      
    MODE_NONE =                     30,
    MODE_SMOKE =                    1,
    MODE_HEATE_END  =               2,
    MODE_HEATE_POWER_LOW =          3,
    MODE_HEATE_SHORT_CIRCUIT=       4,
    //MODE_HEATE_OVER_CURRENT =       6,
    //MODE_HEATE_OVER_HEAT =          7,
    MODE_HEATE_OVER_TIME =          8,
    MODE_CHARGE_IN   =              9,
    MODE_CHARGE_OUT =               10,
    MODE_CHARGE_ING =               11,
    MODE_CHARGE_FULL =              12,
    MODE_CARTRIDGE_IN =	   	        13,
    MODE_CARTRIDGE_OUT=	   	   	   	14,
	MODE_NO_CARTRIDGE =             15,

}eWORK_MODE;
extern SYS_STATE gs_sysState;
extern uint8_t led_runing;
extern uint8_t up_dowm;
#ifdef __cplusplus
}
#endif

#endif /*  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
