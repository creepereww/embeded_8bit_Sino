#include "Define.h"
#include "Global.h"
#include "Display.h"

u16 equ_adc;
u16 g_adc_value = 0;
//u16 last_adc_value = 0;
u8 power_full = 0;
u8 power_on;
uint8_t power_persent1;
uint8_t power_persent10;
uint8_t power_persent;


/****************************************************************************
*
*
*****************************************************************************/
void adcInit(void)
{
    //OEP0 &= DEF_CLR_BIT0;                        //P00为输入口
    //P0ADCR |= DEF_SET_BIT0;                      //使能P00模拟功能
    ADCR0 = 0xab;                      //使能ADC、12位数据H8L4、0通道
    //ADCR1 = 0x81;                      //32分频、内部3v
   	ADCR1 = 0x80;                      //32分频、内部2v
    ADCR2 = 0xff;                      //固定为15ADCLK
}


/****************************************************************************
*
*
*****************************************************************************/
void adcGet(void)
{
   	ADEOC = 0;
    while (!ADEOC);	//丢弃

   	//ADEOC = 0;
    //while (!ADEOC);//

   	g_adc_value = ADRH;
    g_adc_value = (g_adc_value << 4) | (ADRL & 0x0f);
}



/****************************************************************************
*
*
*****************************************************************************/
//--3.2v~4.08v----ADC 2184~2785, 电量+1%，adc+6
//--3.27v~4.15v----ADC 2233~2833;

uint8_t temp_persent;

void getPowerPersent(void)
{
   	if(power_on == 0)
   	{   
   	   	// adcGet();
   	   	// if(g_adc_value >= 2124)  //2124/4096*2.0*4=4.15V
   	   	// {
   	   	//    	power_persent = POWER_PERSENT_MAX;
   	   	// }
   	   	// else if(g_adc_value >= 1638) //1638/4096*2.0*4=3.2V
   	   	// {
   	   	//    equ_adc = 1638;
        //    power_persent = 0;
   	   	//    while(equ_adc < g_adc_value)
   	   	//    {
        //    	   	equ_adc = equ_adc + 5; // 
   	   	//    	   	if(power_persent < POWER_PERSENT_MAX)
   	   	//    	   	{
   	   	//    	   	   	power_persent++;
   	   	//    	   	}
   	   	//    	}
   	   	// }
   	   	// else 
   	   	// {
   	   	//    	power_persent = POWER_PERSENT_MIN;
   	   	// }     
		power_persent = POWER_PERSENT_MAX;
   	   	power_on = 1;  	
   	}

//    	else if(gWorkmode == MODE_SMOKE)
//    	{
//    	   	//if(smoking_time >= 61)  //--30.5s=61*0.5s  //1.2Ω 共580s;//2Ω共730s；
//    	  if(smoking_time >= 49)  //--24.5s=49*0.5s  //1.2Ω 共580s;//2Ω共730s；   
//    	   	{if(power_persent > POWER_PERSENT_MIN)
//    	   	   	{power_persent--;} 
//    	   	   	smoking_time = smoking_time - 49;
//    	   	}
//    	}
   
//    temp_persent = power_persent;
//    power_persent10 = 0;
//    while(temp_persent > 9)
//    	{
//    	   	temp_persent = temp_persent - 10; 
//    	   	power_persent10++;
//    	}
//     power_persent1 = Codedisplay[temp_persent];
//     power_persent10 = Codedisplay[power_persent10];
}