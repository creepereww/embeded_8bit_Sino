#include "Define.h"
#include "Global.h"
#include "px1000drv.h"
#include "Display.h"



u8 gWorkmode;//工作模式
u8 glastWorkmode;//工作模式

u16 sleepcount;
u8 canReadPx1kFlag;
u8 canSmokeFlag;
u8 cantSmokeFlag;
u8 canReadAdcFlag;
u8 px1kstatus1;
u8 px1kstatus0;
u8 px1kdata1;
u8 px1kdata0;
u8 reg_update_4m_ctl;
u8 CARTRIDGE_STATUS;
u8 cartridge_fist;
u8 lcd_on_2s_flag;
//---for oil calc------
uint16_t oil_time;//油量，可吸烟时间 s
uint16_t oil_low_200us;
uint8_t oil_persent;   	//oil level persent
uint8_t oil_persent1;
uint16_t smoke_timeout_200us;  	   	//-单次吸烟时间
//===========================
uint8_t key_k1_flag;
uint8_t key_mi_startflag;
uint8_t key_mi_stopflag;

u8 shortFlag;

//-----for power level calc
u16 heat_200us; 
u16 charge_200us;
u8 smoking_time;
u8 charging_time;
//------for reload charging----
u8 refuse_charge;
u8 vcc_ok_first;
u8 otp_load_finish;

//----for Exception handling -----
u8 px1k_abnormal_reset;
/************************************************
;  *    @函数名          : INIT_RAM
;  *    @说明            : 清RAM
;  *    @输入参数        :
;  *    @返回参数        :
;  ***********************************************/
void INIT_RAM(void)
{
    for (FSR0 = 0; FSR0 < 0xff; FSR0 ++)
    {
        INDF0 = 0x00;
    }
    FSR0 = 0xFF;
    INDF0 = 0x00;
}
/************************************************
;  *    @函数名            : INIT_GPIO
;  *    @说明              : IO初始化
;  *    @输入参数          :
;  *    @返回参数          :
;  ***********************************************/
void INIT_GPIO(void)
{
 // IO数据位
    IOP0 = 0x00;
    IOP1 = 0x01;                       //SCL SDA 高
    IOP2 = 0x04;
 // IO方向 1:out  0:in 
    OEP0 = 0xff;   	   	   	   	   	   	                        
    OEP1 = 0xff;   	   	   	   	   	   	                       
    OEP2 = 0xf7;   	   	   	   	   	   	                       
 // IO口上拉电阻   1:enable  0:disable
    PUP0 = 0x00;
    PUP1 = 0x00;
    PUP2 = 0x00;
 // IO口下拉电阻   1:enable  0:disable
    PDP0 = 0x00;    
   	PDP1 = 0x00;   	//P11 P12下拉
    PDP2 = 0x00;
 // 推挽输出
    PMOD = 0x00;

 // 普通驱动
    DRVCR = 0x80;

	P23KE = 1;
}
/************************************************
;  *    @函数名            : TIMER2_PWM_Init
;  *    @说明              : 定时器2,PWM初始化
;  *    @输入参数          :
;  *    @返回参数          :
;  ***********************************************/
void TIMER2_PWM_Init(void)
{
   	T2CR =  DEF_SET_BIT1;     //Fcpu = 4M,4分频,1uS
    T2CNT = 200-1;
    T2LOAD = 200-1;                                        //200us
    T2DATA = 100;          	  //占空比
   	PWM2EC = 0;            //1:开始/0:关闭；PWM0功能，并禁止输出；
    T2EN = 1;             //1:开启/0:关闭；定时器T0;
   	
}
/************************************************
;  *    @函数名            : INIT_TIMER3
;  *    @说明              : 定时器3初始化 1uS
;  *    @输入参数          :
;  *    @返回参数          :
;  ***********************************************/
void INIT_TIMER3(void)
{
   	T3CR = DEF_SET_BIT1;// Fcpu = 4M,4分频,1uS
    T3CNT =  200 - 1;
    T3LOAD = 200 - 1;                                    // 200US
    T3EN = 1;
    T3IE = 1;
}




/*****************************************************************************************
*
*
*****************************************************************************************/
void clr_breatheduty (void)
{
   	px1kdata0 = 0;
   	px1kdata1 = 0;
    modestart = 0;
	shockflag = 0;
    // shockcount = 0;
//----for clean adc.c init-------
   	// power_full = 0;

//-----for clean led.c init------
    led_smoking = 0;
	// key_mi_status = 0;

}
/*****************************************************************************************
*
*
*****************************************************************************************/
void px1000_init(void)
{
	//状态寄存器
   	uint8_t reg_update_1c = 0x0c; 
   	uint8_t reg_update_1a = 0x07; 
   	px2000_write_reg(0x1a,reg_update_1a);
   	px2000_write_reg(0x1c,reg_update_1c);
//---------------------------------------
    //关闭漏油检测功能
   	// uint8_t reg_update_13 = 0xc0; 
   	// px2000_write_reg(0x13,reg_update_13);
	u8 reg_update_13;
	reg_update_13 = px2000_read_reg(0x13);
	reg_update_13 = reg_update_13 | 0x80;
	px2000_write_reg(0x13,reg_update_13);

   	//关闭烟弹在位检测
   	// uint8_t reg_data_0c;
   	// reg_data_0c = px2000_read_reg(0x0c);
   	// reg_data_0c = reg_data_0c & 0x7f;
   	// px2000_write_reg(0x0c,reg_data_0c);

   	//使能阻值检测；--bit3,1关闭,0开启；
   	uint8_t reg_update_10 = 0xf7;
   	px2000_write_reg(0x10,reg_update_10);

//---------------------------------------
   	//配置空咪相关门限，防止出现自吸；
   	uint8_t reg_update_11;
   	reg_update_11 = px2000_read_reg(0x11);
   	reg_update_11 = reg_update_11 | 0x30;
   	px2000_write_reg(0x11,reg_update_11);

//---------------------------------------
   	uint8_t reg_update_0e = 0xe3; 
	uint8_t reg_update_14 = 0x60;
	uint8_t reg_update_15 = 0xe6; 
	uint8_t reg_update_16 = 0x3e;
   	//设置加热功率值--恒均方根，0Xe3=3.6V2        	
   	px2000_write_reg(0x0e,reg_update_0e);
   	//设置PWM的周期低电平宽度;
   	px2000_write_reg(0x14,reg_update_14);
   	//设置前期爆发功率值;--恒均方根， 0xe6=3.7V2
   	px2000_write_reg(0x15,reg_update_15);
   	//设置前期爆发时长;
   	px2000_write_reg(0x16,reg_update_16);

   	//充电电流设置500mAh
   	// uint8_t reg_update_08;
   	// reg_update_08 = px2000_read_reg(0x08);
   	// reg_update_08 = reg_update_08 | 0x0c;
   	// px2000_write_reg(0x08,reg_update_08);
 
   	// px1kdata0 = 0;
   	// px1kdata1 = 0; 
   	canReadPx1kFlag = 0;
}

void px1k_reload(void)
{
    refuse_charge = 0x8c;
    px2000_write_reg(0x1c,refuse_charge);
    refuse_charge = 0x0c;
    px2000_write_reg(0x1c,refuse_charge);
}

void smoke_act_start(void)
{
	PWM2EC = 1;
	led_smoking = 1;
	smoke_timeout_200us = 0;
	// shortFlag = 0;
}

/***********************************************************************************************
*
*
************************************************************************************************/

void smoke_act_stop(void)
{
	PWM2EC = 0;
	led_smoking = 0;
}

/***********************************************************************************************
*
*
************************************************************************************************/

void px1k_abnormal_rst_check(void){
	if(px1k_abnormal_reset == 0){
		px1kstatus1 = px2000_read_reg(0x21);

		if((px1kstatus1 & DEF_SET_BIT0) == 0){
			px1k_abnormal_reset = 1;
			sleepcount = 0;
		}
		else{
			canReadPx1kFlag = 1;
		}
	}

}

void main(void)
{
	GIE = 0;
   	INIT_RAM();
   	INIT_GPIO();
   	INIT_TIMER3();
	TIMER2_PWM_Init();
   	adcInit();

   	// PX1000_OUTPUT_INT_ENABLE;
	GIE = 1;

   	oil_time = 0;  
   	oil_persent = 3;
   	oil_persent1 = 0x07; 
	power_persent = 0;
   	// CARTRIDGE_STATUS = 0;
   	// cartridge_fist = 0; 
   	lcd_on_2s_flag = 0;
   	// vcc_ok_first = 1;
   	otp_load_finish = 0;
   	
   	heat_200us = 0;
   	// charge_200us = 0;
   	smoking_time = 0;
   	// charging_time = 0;
   	// canReadAdcFlag = 1;
   	
	// shortFlag = 0;
	px1k_abnormal_reset = 0;
	
	power_on = 0;
	smoke_status = 0;
   	led_powerup();
   	px1000_init();
	clr_breatheduty();
   	getPowerPersent();

	
   	gWorkmode = MODE_NONE;
   	glastWorkmode = MODE_NONE;
   	// if(USB_IN == 1)
   	// {
   	//    	usb_in_flag  = 1;
   	//    	usb_in_status = 1;
   	// }

   	canSmokeFlag = 0;
	cantSmokeFlag = 0;
	KBIE = 1;

   	while(1)
   	{
		//MITOU breath start;
		if(key_mi_startflag)
   	   	{
   	   	   	LCD_OFF();
   	   	   	key_mi_startflag = 0;
   	   	   	canReadPx1kFlag = 1;

			smoke_act_start(); 

			gWorkmode = MODE_SMOKE;
		}

   	  // MITOU breath stop
   	  if(key_mi_stopflag)
   	   	{
			key_mi_stopflag = 0;
			smoke_act_stop(); 
			gWorkmode = MODE_NONE;
			canReadPx1kFlag = 1;

   	   	}

		// if(key_mi_startflag){
		// 	smoke_act_start();
		// 	key_mi_startflag = 0;
		// 	canReadPx1kFlag = 1;
		// }
		// if(key_mi_stopflag){
		// 	smoke_act_stop(); 
		// 	key_mi_stopflag = 0;
		// 	canReadPx1kFlag = 1;
		// 	gWorkmode = MODE_NONE;
		// 	glastWorkmode = MODE_SMOKE;
		// }
   	   	if(canReadPx1kFlag)
   	   	{
			// px2000_read_reg(0x2c);
			// px2000_read_reg(0x2d);
			ledcount_100us = 0;
   	   	   	canReadPx1kFlag = 0;
   	   	   	px1kdata0 = px2000_read_reg(0x2c);
   	   	   	px1kdata1 = px2000_read_reg(0x2d);
   	   	   	// if((px1kdata1 & DEF_SET_BIT0) || (px1kdata1 & DEF_SET_BIT1))
   	   	   	// {
   	   	   	//    px1kdata0 = 0;
   	   	   	//    px1kdata1 = 0;
   	   	   	// }
			// canSmokeFlag = 1;
			// cantSmokeFlag = 1;
   	   	   	
   	   	}
   	   	// if(px1kdata1 & DEF_SET_BIT0)
   	   	// {
   	   	//    	gWorkmode = MODE_HEATE_OIL_SPILL;
   	   	// }
   	   	// if(px1kdata0 & DEF_SET_BIT3)
   	   	// {
   	   	//    	gWorkmode = MODE_HEATE_OVER_TIME;
   	   	// }
		if((px1kdata0 == 0xff) || (px1k_abnormal_reset == 1) || (px1kdata1 & DEF_SET_BIT0) || (px1kdata1 & DEF_SET_BIT1)){
			px1k_abnormal_reset = 0;
			px1kdata0 = 0;
			px1kdata1 = 0;
			// gWorkmode = MODE_ABNORMAL;
			gWorkmode = MODE_ABNORMAL;
		}
		else if(px1kdata0 & DEF_SET_BIT0)
   	   	{
   	   	   	gWorkmode = MODE_HEATE_POWER_LOW;
   	   	}
   	   	else if(px1kdata1 & DEF_SET_BIT3 )
   	   	{
   	   	   	gWorkmode = MODE_HEATE_SHORT_CIRCUIT;
			// shortFlag = 1;
   	   	}
		// else if(px1kdata0 & DEF_SET_BIT1)
		// {
   	   	//    	gWorkmode = MODE_HEATE_OVER_CURRENT;
		// }
		else if((px1kdata0 & DEF_SET_BIT1)&&(glastWorkmode != MODE_HEATE_OVER_CURRENT))//
   	   	{
   	   	   	px1kdata0 = px2000_read_reg(0x2c);

   	   	   	if(px1kdata0 & DEF_SET_BIT1)
   	   	   	{
   	   	   	    led_smoking=0;
   	   	   	    gWorkmode = MODE_HEATE_OVER_CURRENT;
   	   	   	}
   	   	}
		// else if(px1kdata0 & DEF_SET_BIT3)
   	   	// {
   	   	//    	gWorkmode = MODE_HEATE_OVER_TIME;
   	   	// }
   	   	// else if((px1kdata0 & DEF_SET_BIT1)&&(glastWorkmode != MODE_HEATE_OVER_CURRENT))
   	   	// {
   	   	//    	px1kdata0 = px2000_read_reg(0x2c);
   	   	//    	if(px1kdata0 & DEF_SET_BIT1)
   	   	//    	{
		// 		smoke_act_stop(); 
		// 		gWorkmode = MODE_HEATE_OVER_CURRENT;
		// 		shortFlag = 1; 	   	   	   
   	   	//    	}
   	   	//    	else 
   	   	//    	{
		// 		smoke_act_stop(); 
   	   	//    	   	gWorkmode = MODE_NONE;
   	   	//    	}
   	   	// }
		// else if(key_mi_stopflag)
   	   	// {
		// 	smoke_act_stop(); 
		// 	// cantSmokeFlag = 0;
		// 	key_mi_stopflag = 0;
		// 	// canReadPx1kFlag = 1;
		// 	gWorkmode = MODE_NONE;
   	   	// }
		// else if(key_mi_startflag && canSmokeFlag)
   	   	// {
   	   	//    	LCD_OFF();
		// 	smoke_act_start(); 
			
		// 	gWorkmode = MODE_SMOKE;
			
		// 	canSmokeFlag = 0;
		// 	shortFlag = 0;
   	   	//    	key_mi_startflag = 0;
   	   	//    	// canReadPx1kFlag = 1;
			
   	   	// }
   	  // MITOU breath stop
   	   	// else if (px1kdata1 & DEF_SET_BIT4)
   	   	// {
   	   	//    	gWorkmode = MODE_SMOKE;
   	   	// }
  	   	else 
   	   	{
			if(led_smoking == 0)
			{
				gWorkmode = MODE_NONE;
			}
   	   	}
		// else{
		// 	smoke_act_stop(); 
		// 	gWorkmode = MODE_ABNORMAL;
		// }
 
		if(gWorkmode != MODE_SMOKE) 
		{
			smoke_act_stop();
		}

 
   	   	switch(gWorkmode)
   	   	{
   	   	   	case MODE_NONE:
   	   	   	   	 clr_breatheduty();
   	   	   	   	 if(sleepcount > 15000)//空闲模式3s休眠
   	   	   	   	 {
					LCD_OFF();
					lcd_on_2s_flag = 0;
   	   	   	   	   	getPowerPersent();
   	   	   	   	   	reg_update_4m_ctl = 0x08;
   	   	   	   	   	px2000_write_reg(0x1c,reg_update_4m_ctl);  	   	   	   	
   	   	   	   	   	GIE =0;
   	   	   	   	   	KBIF = 0;
   	   	   	   	   	INIT_GPIO();
   	   	   	   	   	// PX1000_OUTPUT_INT_ENABLE;
   	   	   	   	   	ADEN = 0;
   	   	   	   	   	ADCR1 = 0;
   	   	   	   	   	Stop();
   	   	   	   	   	// PX1000_OUTPUT_INT_DISABLE;
   	   	   	   	   	adcInit();
   	   	   	   	   	px1000_init();
					
					canReadPx1kFlag = 1;
   	   	   	   	   	sleepcount = 0;
					GIE = 1;

   	   	   	   	 } 
   	   	   	   	 else if((sleepcount < 10000) && (lcd_on_2s_flag == 1))	 
   	   	   	   	 {
   	   	   	   	   	lcd_power_oil(0x03);
					// canReadPx1kFlag = 1;
   	   	   	   	 }
   	   	   	   	 else 
   	   	   	   	 {
   	   	   	   	   	LCD_OFF();
   	   	   	   	   	lcd_on_2s_flag = 0;
   	   	   	   	 } 
   	   	   	   	 if(ledcount_100us>600)
   	   	   	   	 {
   	   	   	   	   	px1000_init();
					px1k_abnormal_rst_check();
   	   	   	   	   	getPowerPersent();
					// lcd_on_2s_flag = 0;
   	   	   	   	   	// canReadPx1kFlag = 1;
   	   	   	   	 }
   	   	   	break;   

   	   	   	case MODE_SMOKE:
   	   	   	   	if(glastWorkmode != gWorkmode)
   	   	   	   	{
   	   	   	   	   	 getPowerPersent();
   	   	   	   	   	 modestart = 1;
   	   	   	   	}
   	   	   	   	lcd_power_oil(0x03);
   	   	   	   	
				// if(px1kstatus0 & DEF_SET_BIT7){
				// 	smoke_act_stop();
				// 	shock_times(5);
				// 	gWorkmode = MODE_NONE;
				// 	glastWorkmode = MODE_NO_CARTRIDGE;
				if(smoke_timeout_200us > 40000)  //8s
				{   
					smoke_act_stop();  	   	   	   
					shock_times(2);
					gWorkmode = MODE_NONE;
					glastWorkmode = MODE_HEATE_OVER_TIME;
				}
				if(ledcount_100us >= 600)
				{
					// px1kstatus0 = px2000_read_reg(0x20);
					px2000_write_reg(0x1c,0x0c);
					px1k_abnormal_rst_check();
					// canReadPx1kFlag = 1;
				}
				lcd_on_2s_flag = 1;
   	   	   	   	 
   	   	   	break;

   	   	   	case MODE_HEATE_POWER_LOW:
   	   	   	   	power_persent = 0;
   	   	   	   	power_persent1 = 0x3f;
   	   	   	   	power_persent10 = 0x3f;
   	   	   	   	shock_times(10);
				lcd_on_2s_flag = 1;
   	   	   	break;

   	   	   	case MODE_HEATE_OVER_CURRENT:
   	   	   	case MODE_HEATE_SHORT_CIRCUIT:
				// if(shortFlag){
					shock_times(3);

					lcd_on_2s_flag = 0;
					// shortFlag = 0;
				// }
				// canReadPx1kFlag = 1;  
			break;
			case MODE_ABNORMAL:
				shock_times(5);
				px1000_init();
				// canReadPx1kFlag = 1;
			break;
			default:
				shock_times(3);
				px1000_init();
   	   	}

		glastWorkmode = gWorkmode; 

   	   	if(heat_200us >= 2500)  //0.5s
   	   	{
   	   	   	heat_200us = 0;
   	   	   	smoking_time++;
   	   	   	if(oil_persent)
   	   	   	{
   	   	   	   	if(oil_time++ >= 1333) //1333*0.5*3=1999.5s
   	   	   	   	{
   	   	   	       	oil_persent--;
   	   	   	       	oil_persent1 = CodeOildisplay[oil_persent];
   	   	   	       	oil_time = 0;
   	   	   	   	}
   	   	   	}
   	   	}
   	   	// if(charge_200us >= 2500)
   	   	// {
   	   	//    	charge_200us = 0;
   	   	//    	charging_time++;
   	   	// }
	}
}


