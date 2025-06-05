#include "seg_drv.h"
#include "main.h"
#include "py32f0xx_hal.h"
#include "myDefine.h"

uint16_t ledcount_200us;
uint8_t ledrefreshflag = 1;
uint8_t smokefreshflag = 1;
uint16_t shockcount;
// uint16_t smokecount;
// uint8_t modestart;
  uint8_t power_persent1;
  uint8_t power_persent10;
  uint8_t oil_persent1;
  uint8_t oil_persent10;
uint8_t power_mode; 

uint8_t num6 = 0;
// uint16_t duty1 = 0;
// uint16_t duty2 = 0;
// uint16_t i1 = 0;
// uint16_t i2 = 0;
// uint8_t j1 = 0;
// uint8_t j2 = 0;
// uint16_t led_delay = 0;
#define  SMOKE_LED_SPEED 50
#define  LED2_DELAY_TIME 300
/*****************************************************************************************
*
*
*****************************************************************************************/
void lcddisplay(uint8_t seg1, uint8_t seg2, uint8_t seg3, uint8_t seg4, uint8_t seg5, uint8_t seg6, uint8_t seg7)
{
     Dis_SEGData1 = seg1;
     Dis_SEGData2 = seg2;
     Dis_SEGData3 = seg3;
     Dis_SEGData4 = seg4; 
	 Dis_SEGData5 = seg5;
	 Dis_SEGData6 = seg6;
     Dis_SEGData7 = seg7;
}

void LCD_OFF(void)
{
     Dis_SEGData1 = 0;
     Dis_SEGData2 = 0;
   	 Dis_SEGData3 = 0;
     Dis_SEGData4 = 0; 
	 Dis_SEGData5 = 0; 
	 Dis_SEGData6 = 0; 
     Dis_SEGData7 = 0; 
}

// void lcd_power_oil(uint8_t seg3)
// {
//      Dis_SEGData1 = power_persent10;
//      Dis_SEGData2 = power_persent1;
//    	 Dis_SEGData3 = seg3;
//      Dis_SEGData4 = oil_persent1; 
// 	 Dis_SEGData5 = power10;
// 	 Dis_SEGData6 = power1;
// }


/*****************************************************************************************
*
*
*****************************************************************************************/

//…œµÁ…¡µ∆
void led_powerup(void)
{
    ledcount_200us = 0;
   	lcddisplay(0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff);
		 White_LED_ON();
   	while(ledcount_200us < 15000);
   	LCD_OFF();
		White_LED_OFF();
   	ledcount_200us = 0;
}

void LCD_ON_REAL(void){
	Dis_SEGData1 = oil_persent10;
    Dis_SEGData2 = oil_persent1|0x80;
  	 Dis_SEGData3 = power_persent10;
    Dis_SEGData4 = power_persent1|0x80;

	 Dis_SEGData5 = 0xff;
	 Dis_SEGData6 = 0xff;

	switch(power_mode){
		case 0:
			Dis_SEGData7 = 0x01|0x08;
			break;
		case 1:
			Dis_SEGData7 = 0x03|0x08;
			break;
		case 2:
			Dis_SEGData7 = 0x07|0x08;
			break;
	}

}
void shock_times(uint8_t times)
{
	uint8_t i;
   	for(i=0; i<times;i++)
   	{
   	   	ledcount_200us = 0;
   	   	LCD_OFF();
   	   	while(ledcount_200us < 2500);
   	   	ledcount_200us = 0;
   	   	lcddisplay(0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff);
   	   	while(ledcount_200us < 5000);
   	}
   	// seg7_shock(power_persent10,power_persent1,LIGHTNING|PERSENT|SYN_W|px1k_lock_unlock,oil_persent1,power10,power1,times);
}


void led_smoke(void)
{
	
	if(0 == ledrefreshflag)
	{return ;}
	ledrefreshflag = 0;
	
	Dis_SEGData1 = power_persent10;
    Dis_SEGData2 = power_persent1|0x80;
  	 Dis_SEGData3 = oil_persent10;
    Dis_SEGData4 = oil_persent1|0x80;
	
	switch(power_mode){
		case 0:
			Dis_SEGData7 = 0x01|0x08;
			break;
		case 1:
			Dis_SEGData7 = 0x03|0x08;
			break;
		case 2:
			Dis_SEGData7 = 0x07|0x08;
			break;
	}

	// if(i1++ < duty1){
	// 	Dis_SEGData6 |= 0b00110011;
	// }
	// else{
	// 	Dis_SEGData6 &= 0b11001100;
	// }

	// if(i1 == SMOKE_LED_SPEED){
	// 	i1 = 0;
	// 	if(j1++ >=2){
	// 		j1=0;
	// 		if(duty1 >= SMOKE_LED_SPEED)
	// 			duty1--;
	// 		else if(duty1 <= 0)
	// 			duty1++;
	// 	}
		
	// }

	// led_delay++;
	// if(led_delay > LED2_DELAY_TIME){
	// 	if(i2++ < duty2){
	// 	Dis_SEGData6 |= 0b11001100;
	// 	}
	// 	else{
	// 	Dis_SEGData6 &= 0b00110011;
	// 	}

	// 	if(i2 == SMOKE_LED_SPEED){
	// 		i2 = 0;
	// 		if(j2++ >=2){
	// 			 j2=0;
	// 			if(duty2 >= SMOKE_LED_SPEED)
	// 				duty2--;
	// 			else if(duty2 <= 0)
	// 				duty2++;
	// 		}
			
	// 	}
	// }
static uint8_t arr_seg6[3] = {0b00110011, 0b11111111, 0b00000000};

		if(shockcount++ < 2400)
	{
		if(smokefreshflag == 1){
			smokefreshflag = 0;
			Dis_SEGData6 = arr_seg6[num6];
			if(num6++ > 2) num6 = 0;
		}
		if(shockcount % 1200 == 0){
			if(Dis_SEGData5 <  0b00001111){
				Dis_SEGData5 = 0b00000001 + (Dis_SEGData5<<1);
			}
			else{
				Dis_SEGData5 = ((Dis_SEGData5&(0b10000000)) && 0b10000000) + (Dis_SEGData5<<1);
			}
			
		}
	}
	else{
		smokefreshflag = 1;
		shockcount = 0;
		//if(Dis_SEGData6 == 0b11111111) Dis_SEGData6 = 0;
	}



	// if(shockcount++ < 1800)
	// {
	// 	if(smokefreshflag == 1){
	// 		smokefreshflag = 0;
	// 		if(Dis_SEGData5 <  0b00001111){
	// 			Dis_SEGData5 = 0b00000001 + (Dis_SEGData5<<1);
	// 		}
	// 		else{
	// 			Dis_SEGData5 = ((Dis_SEGData5&(0b10000000)) && 0b10000000) + (Dis_SEGData5<<1);
	// 		}	
	// 	}
	// }
	// else{
	// 	shockcount = 0;
	// 	smokefreshflag = 1;
	// }
	
	// if(shockcount++ < 3000)
	// {
	// 	if(smokefreshflag == 1){
	// 		smokefreshflag = 0;
	// 		Dis_SEGData6 = 0b00010001 + (Dis_SEGData6<<1);
	// 	}
	// 	if(shockcount % 1500 == 0){
	// 		if(Dis_SEGData5 <  0b00001111){
	// 			Dis_SEGData5 = 0b00000001 + (Dis_SEGData5<<1);
	// 		}
	// 		else{
	// 			Dis_SEGData5 = Dis_SEGData5&(0b10000000) + (Dis_SEGData5<<1);
	// 		}
			
	// 	}
	// }
	// else{
	// 	smokefreshflag = 1;
	// 	shockcount = 0;
	// 	if(Dis_SEGData6 == 0b11111111) Dis_SEGData6 = 0;
	// }
}


void led_lowpower(void)
{
	shock_times(10);
}
void led_shortcircuit(void){
	// led_on_2s = 1;
}
void led_opencircuit(void){
	shock_times(3);
}


void chargingBlink(void)
{
      if(0 == ledrefreshflag)
   	  {return ;}
      ledrefreshflag = 0;

      if(0 == shockcount++)
   	  {
	Dis_SEGData1 = oil_persent10;
    Dis_SEGData2 = oil_persent1|0x80;
  	 Dis_SEGData3 = power_persent10;
    Dis_SEGData4 = power_persent1|0x80;
	Dis_SEGData5 = 0;
    Dis_SEGData6 = 0;
  	 Dis_SEGData7 = 0;
   	  }
      else if(1500 == shockcount)
   	  {
		Dis_SEGData4 &= 0x7f;
   	  }
      else if(3000 < shockcount)
      {
		shockcount = 0; 
   	 }
}


void led_chargeout(void){
	// led_on_2s = 1;
}




void chargefullBlink(void)
{
    //  led_on_10s = 1;
}











