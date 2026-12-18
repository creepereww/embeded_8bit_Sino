

#include "main.h"
#include "mydefine.h"
#include "gpio.h"

/* Private define ------------------------------------------------------------*/


/* Private variables ---------------------------------------------------------*/


void ConfigureEXTI(void)
{
  GPIO_InitTypeDef  GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();                  /* Enable GPIOA clock */
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE(); 

  //USB插入 PULLDOWN;
  GPIO_InitStruct.Pull  = GPIO_PULLDOWN;
  GPIO_InitStruct.Mode  = GPIO_MODE_EVT_RISING; /* GPIO mode is a falling edge event */
  GPIO_InitStruct.Pin =  GPIO_PIN_5;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  
  //按键输入 NO PULL
  GPIO_InitStruct.Mode  = GPIO_MODE_EVT_RISING; /* GPIO mode is a falling edge event */
  GPIO_InitStruct.Pull  = GPIO_NOPULL;           /* pull up */
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;  /* The speed is high */
  GPIO_InitStruct.Pin = GPIO_PIN_2;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  
  //咪头输入 NO PULL
  GPIO_InitStruct.Mode  = GPIO_MODE_EVT_RISING;    
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
  GPIO_InitStruct.Pin = GPIO_PIN_4;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  
  //烟弹在位
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
  GPIO_InitStruct.Mode  = GPIO_MODE_EVT_RISING_FALLING;
  GPIO_InitStruct.Pin = GPIO_PIN_3;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

}

void GpioInit(void)
{
    GPIO_InitTypeDef  GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();                 
    __HAL_RCC_GPIOC_CLK_ENABLE();

    GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
//SEG
		
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
		
    GPIO_InitStruct.Pin = GPIO_PIN_6;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_5;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		
    GPIO_InitStruct.Pin = GPIO_PIN_4;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		
    GPIO_InitStruct.Pin = GPIO_PIN_3;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
		
    GPIO_InitStruct.Pin = GPIO_PIN_1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    
		
    // GPIO_InitStruct.Mode  = GPIO_MODE_INPUT; /* GPIO mode is a falling edge event */
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull  = GPIO_NOPULL;           /* pull up */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;  /* The speed is high */
    
    // GPIO_InitStruct.Pin = GPIO_PIN_0;
    // HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // GPIO_InitStruct.Pin = GPIO_PIN_6;
    // HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

//		GPIO_InitStruct.Pin = GPIO_PIN_5;
//    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		//SEG
    // GPIO_InitStruct.Pin = GPIO_PIN_0;
    // HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    // GPIO_InitStruct.Pin = GPIO_PIN_6;
    // HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    // GPIO_InitStruct.Pin = GPIO_PIN_5;
    // HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    // GPIO_InitStruct.Pin = GPIO_PIN_4;
    // HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    // GPIO_InitStruct.Pin = GPIO_PIN_3;
    // HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    // GPIO_InitStruct.Pin = GPIO_PIN_0;
    // HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    // GPIO_InitStruct.Pin = GPIO_PIN_0;
    // HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    // GPIO_InitStruct.Pin = GPIO_PIN_1;
    // HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
   
    //LED
    GPIO_InitStruct.Pin = GPIO_PIN_1;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
		
		
    GPIO_InitStruct.Pin = GPIO_PIN_1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

 ////////////////////////////??????IO?/////////////////////   
    GPIO_InitStruct.Mode  = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
 ////////////////////////////??????IO?/////////////////////   
    // GPIO_InitStruct.Mode  = GPIO_MODE_ANALOG;
    // GPIO_InitStruct.Pull  = GPIO_NOPULL;
    // GPIO_InitStruct.Pin = GPIO_PIN_5;
    // HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // //GPIO_InitStruct.Pin = GPIO_PIN_1|GPIO_PIN_3;
	// GPIO_InitStruct.Pin = GPIO_PIN_1;
    // HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    
    // GPIO_InitStruct.Pin = GPIO_PIN_0;
    // HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
}

//?????????
// void ConfigHeatTestMode(void)
// {
//     GPIO_InitTypeDef  GPIO_InitStruct = {0};
    
//     GPIO_InitStruct.Mode  = GPIO_MODE_EVT_RISING_FALLING; /* GPIO mode is a falling edge event */
//     GPIO_InitStruct.Pull  = GPIO_NOPULL;//GPIO_PULLUP;           /* pull up */
//     GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;  /* The speed is high */
//     GPIO_InitStruct.Pin = GPIO_PIN_3;
//     HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
// }


#define DEBUG 1

void stopledIO(void){
  GPIO_InitTypeDef  GPIO_InitStruct = {0};

  GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    //SEG
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_6;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_5;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_4;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_3;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_0;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_0;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    P_SMG_PIN1_L();
    P_SMG_PIN2_L();
    P_SMG_PIN3_L();
    P_SMG_PIN4_L();
    P_SMG_PIN5_L();
    P_SMG_PIN6_L();
    P_SMG_PIN7_L();
    P_SMG_PIN8_L();
}

void stopmodeIO(void)
{
    stopledIO();
    GPIO_InitTypeDef  GPIO_InitStruct = {0};

    
    //??GPIOB_PIN7????????,?????????
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Pin = GPIO_PIN_7;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);

    
    //??GPIOB??????????,?????GPIO?????????,????/?????,??????
    
#if !DEBUG
    GPIO_InitStruct.Mode  = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    //GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_3;
	// GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_3;
    GPIO_InitStruct.Pin = GPIO_PIN_6;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
#endif
    

    


    
//     GPIO_InitStruct.Pin = GPIO_PIN_1|GPIO_PIN_3|GPIO_PIN_6;
// #if !DEBUG
//     GPIO_InitStruct.Pin |= GPIO_PIN_2;
// #endif
//     HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
}


