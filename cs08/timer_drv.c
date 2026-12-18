#include "main.h"
#include "timer_drv.h"
#include "seg.h"
#include "seg_drv.h"
/* Private define ------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef    TimHandle;

/* Private user code ---------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/



/**
  * @brief  Tim Period Elaspsed Callback Function
  * @param  None
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    // time_200us++;
  	ledcount_200us++;
	  ledrefreshflag = 1;
    DisplayScanService();
	
    gs_sysState.timer1ms++;
	
		

    gs_sysState.breathtime1ms++;
    gs_sysState.shockcount1ms++;
	

		
    gs_sysState.sleeptime1ms++;

	
}

/**
  * @brief  TIM Config
  * @param  None
  * @retval None
  */
void Timer1Init(void)
{ 
  /* TIM1 */
  TimHandle.Instance = TIM1;                                                  
  
  /* Period = 3000 - 1 */
  TimHandle.Init.Period            = 200 - 1;                                     

  /* Prescaler = 8000 - 1 */
  TimHandle.Init.Prescaler         = 24 - 1;                                 

  /* ClockDivision = 0 */
  TimHandle.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;                  

  /* Counter direction = Up */
  TimHandle.Init.CounterMode       = TIM_COUNTERMODE_UP;                      

  /* Repetition = 0 */
  TimHandle.Init.RepetitionCounter = 1 - 1;                                   

  /* Auto-reload register not buffered */
  TimHandle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;          

  /* Initialize TIM1 */
  if (HAL_TIM_Base_Init(&TimHandle) != HAL_OK)                                
  {
    APP_ErrorHandler();
  }
    HAL_TIM_Base_Start_IT(&TimHandle);
}

