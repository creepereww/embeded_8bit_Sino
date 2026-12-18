/**
  ******************************************************************************
  * @file    main.c
  * @author  MCU Application Team
  * @brief   Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2023 Puya Semiconductor Co.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by Puya under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "mydefine.h"
#include "seg.h"
#include "seg_drv.h"
//#include "pwm_drv.h"
//#include "spi_drv.h"
#include "gpio.h"
#include "adc_drv.h"
#include "timer_drv.h"
//#include "key.h"
//#include "led.h"
//#include "calcworkmode.h"
/* Private define ------------------------------------------------------------*/


/* Private variables ---------------------------------------------------------*/
SYS_STATE gs_sysState;
uint8_t led_runing = 0;
uint8_t alarm_heat_short = 0;
uint8_t alarm_power_low = 0;
uint8_t key_runing = 0;
uint8_t heat_inout_check_en = 0;
//uint8_t last_smoke_state = 0;
uint8_t led_on_2s = 0;

/* Private user code ---------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/

extern void delay(uint32_t i);


void stopMCU(void)
{
    LCD_OFF(); 
    White_LED_ON();
    HAL_SuspendTick();
    HAL_TIM_Base_Stop_IT(&TimHandle);
//    AllLedOff();  
  //  HEAT_RES_DETECT_DISABLE();    
   
    //HAL_ADC_DeInit(&hadc);  //非常需要屏蔽，否则会导致待机电流达到76uA；
    HAL_TIM_Base_DeInit(&TimHandle);
 //   HAL_TIM_Base_DeInit(&PWMTimHandle);
//    HAL_SPI_DeInit(&Spi1Handle);
    stopmodeIO();
    // Entering STOP mode 
    HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON, PWR_STOPENTRY_WFE);
    // Restore systick 
    HAL_ResumeTick();
    
    ConfigureEXTI();
    GpioInit();
    HAL_TIM_Base_Start_IT(&TimHandle);
//	GetKeyValue();
//    PWMInit();
    Timer1Init();
    // LCD_Init();
	//clealAllscreen();
    //DispRefresh();
    //UI_Main(gs_sysState.batNomber);
//    RGBLEDInit();
    // CHG_ENABLE();
    gs_sysState.sleeptime1ms = 0;
	led_on_2s = 0;
}
#if 0
static void APP_SystemClockConfig(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /* Oscillator configuration */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE | RCC_OSCILLATORTYPE_HSI | RCC_OSCILLATORTYPE_LSI | RCC_OSCILLATORTYPE_LSE; /* Select oscillator HSE, HSI, LSI, LSE */
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;                           /* Enable HSI */
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;                           /* HSI 1 frequency division */
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_24MHz;  /* Configure HSI clock 24MHz */
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS_DISABLE;               /* Close HSE bypass */
  RCC_OscInitStruct.LSIState = RCC_LSI_OFF;                          /* Close LSI */
  /*RCC_OscInitStruct.LSICalibrationValue = RCC_LSICALIBRATION_32768Hz;*/
  RCC_OscInitStruct.LSEState = RCC_LSE_OFF;                          /* Close LSE */
  /*RCC_OscInitStruct.LSEDriver = RCC_LSEDRIVE_MEDIUM;*/
  /* Configure oscillator */
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    APP_ErrorHandler();
  }

  /* Clock source configuration */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1; /* Choose to configure clock HCLK, SYSCLK, PCLK1 */
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSISYS; /* Select HSISYS as the system clock */
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;        /* AHB clock 1 division */
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;         /* APB clock 1 division */
  /* Configure clock source */
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    APP_ErrorHandler();
  }
}
#endif
/**
  * @brief  Main program.
  * @retval int
  */
int main(void)
{
    HAL_Init();
    
    ConfigureEXTI();
    GpioInit();
    // ledGPIOInit();
//    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
//    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_RESET);
 //   PWMInit();
    Timer1Init();
    
 uint8_t initflag = 1; 
    
	// White_LED_OFF();
	//	led_powerup();
  //  RGBLEDInit();
	//按键状态监测和执行；
	//if(gs_sysState.workmode != MODE_SMOKE)
  // led_powerup();
  uint8_t num = 0;
  uint8_t temp_persent;
  power_mode = 0;
	led_powerup();
  uint8_t i =0;
  while (1)
  {
    
    //led_powerup();
  //   __HAL_RCC_GPIOA_CLK_ENABLE();                  /* Enable GPIOA clock */
  // __HAL_RCC_GPIOB_CLK_ENABLE();
  // __HAL_RCC_GPIOC_CLK_ENABLE(); 

    // if((GetUsbState() == 1)) // 
    // {			
    //   gs_sysState.sleeptime1ms = 0;
    //   chargingBlink();
    // }
    switch (i)
    {
    case 0:
      led_smoke();
		initflag = 1;
      break;
    case 1:
      led_smoke();
      break;
    case 2:
      led_smoke();
		if(initflag){
			initflag = 0;
			power_mode++;
        if(power_mode>3) power_mode = 0;
		}
				
      break;
    // case 3:
    //   // led_lowpower();
    //   break;
    default:
      break;
    }
    // if((GetKeyState() == 1) )
		// 	{
    //     gs_sysState.sleeptime1ms = 0;

    //       LCD_ON_REAL();
		// 	}

	 if((GetSmokeState() == 1))
	 {
      
		 gs_sysState.sleeptime1ms = 0;

     ////////////////calc number seg/////
        temp_persent = num;
   power_persent10 = 0;
   while(temp_persent > 9)
   	{
   	   	temp_persent = temp_persent - 10; 
   	   	power_persent10++;
   	}
    power_persent1 = Codedisplay[temp_persent];
    power_persent10 = Codedisplay[power_persent10];
    oil_persent1 =  power_persent1;
    oil_persent10 =  power_persent10;
///////////////////////////////////////
    num++;
          if(num>=100){
            num = 0;
          }
        


        i++;
        if(i>3) i=0;
    HAL_Delay(1000);

	 }
   
   if((gs_sysState.sleeptime1ms > 50000)){
		//  duty1 = 0;
		//  duty2 = 0;
		//  i1 = 0;
		//  i2 = 0;
		//  j1 = 0;
		//  j2 = 0;
    //  led_delay = 0;
     num6 = 0;
		shockcount = 0;
    stopMCU();
   }
  }
}



/**
  * @brief  This function is executed in case of error occurrence.
  * @param  None
  * @retval None
  */
void APP_ErrorHandler(void)
{
  while (1)
  {
  }
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

  /* Infinite loop */
  while (1)
  {
  }
}
#endif /* USE_FULL_ASSERT */


/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
