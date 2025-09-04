#include "Define.h"
#include "Global.h"
#include "px1000drv.h"
#include "Display.h"


uint16_t ledcount_100us;
uint8_t ledrefreshflag = 1;
u8 led_smoking;
u8 shockflag = 0;

uint8_t g_ledcycle_cnt;
uint8_t g_breatheduty;
//uint8_t smokingreadpx1k;
//uint8_t g_breatheduty2;
uint16_t ledondelay;
uint8_t fromlighttodark;
//uint8_t ledrefreshflag;
uint16_t shockcount;
uint8_t shockblinkcunt;
uint8_t modestart;
uint8_t Shock_Flag;

/*****************************************************************************************
*
*
*****************************************************************************************/
void lcddisplay(uint8_t seg1, uint8_t seg2, uint8_t seg3, uint8_t seg4)
{
     Dis_SEGData1 = seg1;
     Dis_SEGData2 = seg2;
     Dis_SEGData3 = seg3;
     Dis_SEGData4 = seg4;  
}

void LCD_OFF(void)
{
   	lcddisplay(0, 0, 0, 0); 
}

void lcd_power_oil(uint8_t seg3)
{
     Dis_SEGData1 = power_persent10;
     Dis_SEGData2 = power_persent1;
   	 Dis_SEGData3 = seg3;
     Dis_SEGData4 = oil_persent1; 
}

void lcd_smoke(void)
{
     Dis_SEGData1 = power_persent10;
     Dis_SEGData2 = power_persent1;
   	 Dis_SEGData3 = 0x03;
     
	 if(oil_time >= 2380){//2380-1600=780
		if(count_oilshock < 10){
			if(ledcount_200us <= 1250){
			Dis_SEGData4 = 0x04;
			}else if(ledcount_200us <= 2500){
				Dis_SEGData4 = 0x00;
			}else{
				ledcount_200us = 0;
				count_oilshock++;
			}
			Shock_Flag = 1;
		}else{
			Shock_Flag = 0;
		}
	 }else{
		Dis_SEGData4 = oil_persent1; 
	 }

}
/*****************************************************************************************
*
*
*****************************************************************************************/

//上电闪灯
void led_powerup(void)
{
    ledcount_100us = 0;
   	lcddisplay(0x7f, 0x7f, 0x03, 0x07);
   	while(ledcount_100us < 10000);
   	LCD_OFF();
   	ledcount_100us = 0;
}



/*****************************************************************************************
*
*
*****************************************************************************************/
//数码管全闪烁次数
void seg7_shock(uint8_t seg1, uint8_t seg2, uint8_t seg3, uint8_t seg4, u8 times)
{
   	u8 i;
   	for(i=0; i<times;i++)
   	{
   	   	ledcount_100us = 0;
   	   	LCD_OFF();
   	   	while(ledcount_100us < 1250);
   	   	ledcount_100us = 0;
   	   	lcddisplay(seg1,seg2,seg3,seg4);
   	   	while(ledcount_100us < 1250);
   	}
   	LCD_OFF();
   	px2000_read_reg(0x2c);
   	px2000_read_reg(0x2d); 
   	canReadPx1kFlag = 1;
   	// ShutDown_Flag = 0;
   	gWorkmode = MODE_NONE;
}

void shock_times(uint8_t times)
{
   	seg7_shock(power_persent10,power_persent1,LIGHTNING|PERSENT,oil_persent1,times);
}









