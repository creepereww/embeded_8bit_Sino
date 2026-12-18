#include "main.h"
#include "adc_drv.h"
//#include "led.h"
#include "gpio.h"
/* Private define ------------------------------------------------------------*/


/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef             hadc; //ADC 句柄（ADC_HandleTypeDef），存储 ADC 外设的配置和状态。
static ADC_ChannelConfTypeDef        sConfig; //ADC 通道配置结构体（ADC_ChannelConfTypeDef），用于动态配置 ADC 通道参数。

uint32_t APP_ADCConvert(uint32_t Channel)
{
  uint16_t adcvalue = 0;
  
    //APP_ADCConfig();
  /* Configure channel need ADC is disable */
  if(READ_BIT(hadc.Instance->CR, ADC_CR_ADEN) == ADC_CR_ADEN)
  {
    __HAL_ADC_DISABLE(&hadc);//禁用 ADC（避免配置冲突）。
  }
    
  /* Config selected channels */
  sConfig.Rank         = ADC_RANK_CHANNEL_NUMBER;                             
  sConfig.Channel      = Channel;                                      
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)                       /* Configure ADC Channel */
  {
    APP_ErrorHandler();
  }
  
  if(Channel == ADC_CHANNEL_VCC)
  {
      HAL_ADC_ConfigVrefBuf(&hadc,ADC_VREFBUF_VCCA);
  }
  else
  {
    /* Configure VrefBuf 2.5V */  
    HAL_ADC_ConfigVrefBuf(&hadc,ADC_VREFBUF_2P5V);
  }
  
  /* ADC Start */
  HAL_ADC_Start(&hadc);  
  
  /* Polling for ADC Conversion */
  HAL_ADC_PollForConversion(&hadc, 1000000);        
  
  /* Get ADC Value */
  adcvalue = HAL_ADC_GetValue(&hadc);     
  
  /* Disable ADC to clear channel configuration */
  __HAL_ADC_DISABLE(&hadc);
  
  /* Clear the selected channels */
  sConfig.Rank         = ADC_RANK_NONE;                             
  sConfig.Channel      = Channel;                                      
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)                       /* Configure ADC Channel */
  {
    APP_ErrorHandler();
  }
  
  return (uint32_t)adcvalue;
}

/**
  * @brief  ADC configuration function
  * @param  None
  * @retval None
  */
void APP_ADCConfig(void)
{
  __HAL_RCC_ADC_CLK_ENABLE();                                                /* Enable ADC clock */

  hadc.Instance = ADC1;
  
  hadc.Init.ClockPrescaler        = ADC_CLOCK_SYNC_PCLK_DIV4;                /* Set ADC clock*/
  hadc.Init.Resolution            = ADC_RESOLUTION_12B;                      /* 12-bit resolution for converted data */
  hadc.Init.DataAlign             = ADC_DATAALIGN_RIGHT;                     /* Right-alignment for converted data */
  hadc.Init.ScanConvMode          = ADC_SCAN_DIRECTION_FORWARD;              /* Scan sequence direction: forward */
  hadc.Init.EOCSelection          = ADC_EOC_SINGLE_CONV;                     /* Single Conversion */
  hadc.Init.LowPowerAutoWait      = DISABLE;                                 /* Auto-delayed conversion feature disabled */
  hadc.Init.ContinuousConvMode    = DISABLE;                                 /* Continuous mode disabled to have only 1 conversion at each conversion trig */
  hadc.Init.DiscontinuousConvMode = DISABLE;                                 /* Disable discontinuous mode */
  hadc.Init.ExternalTrigConv      = ADC_SOFTWARE_START;                      /* Software start to trig the 1st conversion manually, without external event */
  hadc.Init.ExternalTrigConvEdge  = ADC_EXTERNALTRIGCONVEDGE_NONE;           /* Parameter discarded because software trigger chosen */
  hadc.Init.Overrun               = ADC_OVR_DATA_OVERWRITTEN;                /* DR register is overwritten with the last conversion result in case of overrun */
  hadc.Init.SamplingTimeCommon    = ADC_SAMPLETIME_239CYCLES_5;              /* The channel sampling time is 239.5 ADC clock cycles */
 
  HAL_ADC_DeInit(&hadc);
 
  if (HAL_ADC_Init(&hadc) != HAL_OK)                                         /* ADC initialization */
  {
    APP_ErrorHandler();
  }
 
  if (HAL_ADCEx_Calibration_Start(&hadc) != HAL_OK)                           /* ADC Calibration */
  {
    APP_ErrorHandler();
  }
}

void AdcCalibration(void)
{
    __HAL_RCC_ADC_CLK_ENABLE(); //使能 ADC1 时钟
    HAL_ADC_Calibration_Start(&hadc); //使能校准
        
     HAL_Delay(100);
}

uint8_t calcBatPersent(void)
{
    if(gs_sysState.vBAT < 3200)
    {
        return 0;
    }
    else if(gs_sysState.vBAT > 4170)
    {
        return 100;
    }
    else
    {
        return (uint8_t)(100*(gs_sysState.vBAT - 3200)/(4170-3200));
    }
}
//计算电池格数和对应的闪灯颜色
// void calcBatNoColor(void)
// {
//     if(gs_sysState.batPersent > 90)
//     {
//         gs_sysState.batColor = COLOR_G;
//         gs_sysState.batNomber = 4;
//     }
//     else if(gs_sysState.batPersent > 65)
//     {
//         gs_sysState.batColor = COLOR_B;
//         gs_sysState.batNomber = 3;
//     }
//     else if(gs_sysState.batPersent > 40)
//     {
//         gs_sysState.batColor = COLOR_YELLOW;
//         gs_sysState.batNomber = 2;
//     }
//     else if(gs_sysState.batPersent > 15)
//     {
//         gs_sysState.batColor = COLOR_R;
//         gs_sysState.batNomber = 1;
//     }
//     else
//     {
//         gs_sysState.batColor = COLOR_R;
//         gs_sysState.batNomber = 0;
//     }
// }

//读取电池电压
float GetVBat(void)
{
    APP_ADCConfig();
    
    return 1200.0*4096/APP_ADCConvert(ADC_CHANNEL_VCC);
}

