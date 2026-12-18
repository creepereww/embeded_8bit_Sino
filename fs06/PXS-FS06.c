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
u8 ShutDown_Flag;
//-----for power level calc
u16 heat_200us; 
u16 charge_200us;
u8 smoking_time;
u8 charging_time;
//------for reload charging----
u8 refuse_charge;
u8 vcc_ok_first;
u8 otp_load_finish;
u8 count_oilshock;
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
/*
void LVD_SET(void)
{
   	//LVDCR = 0xc8; // 2.8V
   	LVDCR = 0xb8; // 2.6V
}
*/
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
   	PDP1 = 0x20;   	//P11 P12 P15下拉
    PDP2 = 0x00;
 // 推挽输出
    PMOD = 0x00;

 // 普通驱动
    DRVCR = 0x80;

   	KEY_MI_INT_ENABLE;
}
/************************************************
;  *    @函数名            : TIMER2_PWM_Init
;  *    @说明              : 定时器2,PWM初始化
;  *    @输入参数          :
;  *    @返回参数          :
;  ***********************************************/
void TIMER2_PWM_Init(void)
{
   	T2CR =  DEF_SET_BIT1 ;    //Fcpu = 4M,4分频,1uS
    T2CNT = 200-1;
    T2LOAD = 200-1;                                        //100us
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
   	led_smoking = 0;
    // modestart = 0;
   	// shockflag = 0;
    // shockcount = 0;
//----for clean adc.c init-------
   	// power_full = 0;

//-----for clean led.c init------
    // led_smoking = 0;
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
   	uint8_t reg_update_13; 
   	reg_update_13 = px2000_read_reg(0x13);
   	reg_update_13 = reg_update_13 | 0x80;
   	px2000_write_reg(0x13,reg_update_13);
   	// reg_data_0c = px2000_read_reg(0x0c);
   	// reg_data_0c = reg_data_0c & 0x7f;
   	// px2000_write_reg(0x0c,reg_data_0c);

   	//使能阻值检测；--bit3,1关闭,0开启；
   	// uint8_t reg_update_10 = 0xf7;
   	// px2000_write_reg(0x10,reg_update_10);

   	/*
   	uint8_t reg_data_0c;
   	reg_data_0c = px2000_read_reg(0x0c);
   	reg_data_0c = reg_data_0c | 0x10;
   	px2000_write_reg(0x0c,reg_data_0c);
   	*/



   	// px2000_write_reg(0x0c,reg_data_0c);
//---------------------------------------
   	//配置空咪相关门限，防止出现自吸；
   	uint8_t reg_update_11;
   	reg_update_11 = px2000_read_reg(0x11);
   	reg_update_11 = reg_update_11 | 0x3b;
   	//reg_update_11 = reg_update_11 | 0x38;
   	px2000_write_reg(0x11,reg_update_11);

//---------------------------------------


   	uint8_t reg_data_0d;
   	reg_data_0d = px2000_read_reg(0x0d);
   	reg_data_0d = reg_data_0d | 0x08;
   	px2000_write_reg(0x0d,reg_data_0d);

   	uint8_t reg_update_0e = 0xf6; //恒压  3.75v
   	uint8_t reg_update_14 = 0x7f;
   	uint8_t reg_update_15 = 0xf6; 
   	uint8_t reg_update_16 = 0x3e;



   	/*
   	uint8_t reg_data_10;
   	reg_data_10 = px2000_read_reg(0x10);
   	reg_data_10 = reg_data_10 | 0x08;
   	px2000_write_reg(0x10,reg_data_10);

   	uint8_t reg_update_0e = 0x55; //13.92
   	uint8_t reg_update_14 = 0x0a;//40us
   	uint8_t reg_update_15 = 0xd7; //14.25
   	uint8_t reg_update_16 = 0x14;//100ms
   	*/
   	//设置加热功率值--恒功率
   	px2000_write_reg(0x0e,reg_update_0e);
   	//设置PWM的周期低电平宽度;
   	px2000_write_reg(0x14,reg_update_14);
   	//设置前期爆发功率值;--恒均方根， 0xe8=3.7V2
   	px2000_write_reg(0x15,reg_update_15);
   	//设置前期爆发时长;
   	px2000_write_reg(0x16,reg_update_16);

   	px1kdata0 = 0;
   	px1kdata1 = 0; 
   	//canReadPx1kFlag = 0;
}



void smoke_act_start(void)
{
   //  	PWM2EN = 1;
   // PWM2OE = 1;
   	PWM2EC = 1;
   	led_smoking = 1;
   	smoke_timeout_200us = 0;
   	ledcount_200us = 0;
   	count_oilshock = 0;
   	// shortFlag = 0;
}

/***********************************************************************************************
*
*
************************************************************************************************/

void smoke_act_stop(void)
{
   //  	PWM2EN = 0;
   // PWM2OE = 0;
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

void px1k_reload(void)
{
    refuse_charge = 0x8c;
    px2000_write_reg(0x1c,refuse_charge);
    refuse_charge = 0x0c;
    px2000_write_reg(0x1c,refuse_charge);
}

void px1k_soft_rst(void)
{
   	ledcount_100us = 0;
   	px2000_write_reg(0x1c,0x2d);
   	px2000_write_reg(0x1c,0x2c);
   	while (ledcount_100us< 250);
   	ledcount_100us = 0;
   	otp_load_finish = 0;
}



void main(void)
{
   	GIE = 0;
   	INIT_RAM();
   	INIT_GPIO();
   	INIT_TIMER3();
   	TIMER2_PWM_Init();
   	adcInit();
   	//LVD_SET();
   	GIE = 1;
   	oil_time = 0;  
   	ShutDown_Flag = 0;
   	oil_persent = 3;
   	oil_persent1 = 0x07; 
   	power_persent = POWER_PERSENT_MAX;
   	power_persent1 = 0x6F;
   	power_persent10 = 0x6F;
   	// power_persent = 0; 
   	lcd_on_2s_flag = 0;
   	led_smoking = 0;
   	otp_load_finish = 0;   	
   	heat_200us = 0;
   	smoking_time = 0;
   	px1k_abnormal_reset = 0;
   	
   	// power_on = 0;
   	smoke_status = 0;
   	led_powerup();
   	px1000_init();
   	clr_breatheduty();
   	// getPowerPersent();

   	gWorkmode = MODE_NONE;
   	glastWorkmode = MODE_NONE;

   	canSmokeFlag = 0;
   	cantSmokeFlag = 0;
   	KBIE = 1;

   	while(1)
   	{
   	   	if(key_mi_startflag){
   	   	   	LCD_OFF();
   	   	   	key_mi_startflag = 0;
   	   	   	canReadPx1kFlag = 1;
   	   	   	if(ShutDown_Flag){
   	   	   	   	gWorkmode = MODE_HEATE_POWER_LOW;
   	   	   	   	led_smoking = 1;
   	   	   	}else{
   	   	   	   	smoke_act_start();
   	   	   	   	gWorkmode = MODE_SMOKE;
   	   	   	}
   	   	   	
   	   	}
   	   	if(key_mi_stopflag){
   	   	   	smoke_act_stop();
   	   	   	gWorkmode = MODE_NONE; 
   	   	   	key_mi_stopflag = 0;
   	   	   	canReadPx1kFlag = 1;
   	   	}
   	   	if(canReadPx1kFlag)
   	   	{
   	   	   	px1kdata0 = px2000_read_reg(0x2c);
   	   	   	px1kdata1 = px2000_read_reg(0x2d);
   	   	   	if (px1kdata1 & DEF_SET_BIT1)
   	   	   	{
   	   	   	   	px1kdata0 = 0;
   	   	   	   	px1kdata1 = 0;
   	   	   	}
   	   	   	ledcount_100us = 0;
   	   	   	canReadPx1kFlag = 0;
   	   	}

   	   	//if(LVDF == 1){ 
   	   	  //   	gWorkmode = MODE_HEATE_POWER_LOW;
   	   	//}
   	   	//else 
   	   	if((px1kdata0 == 0xff) || (px1k_abnormal_reset == 1)){
   	   	   	px1k_abnormal_reset = 0;
   	   	   	px1kdata0 = 0;
   	   	   	px1kdata1 = 0;
   	   	   	gWorkmode = MODE_HEATE_OVER_CURRENT;
   	   	}
   	   	else if(px1kdata1 & DEF_SET_BIT3 )
   	   	{
   	   	   	gWorkmode = MODE_HEATE_SHORT_CIRCUIT;
   	   	}
   	   	else if((px1kdata0 & DEF_SET_BIT1)&&(glastWorkmode != MODE_HEATE_OVER_CURRENT))
   	   	{
   	   	   	px1kdata0 = px2000_read_reg(0x2c);
   	   	   	if(px1kdata0 & DEF_SET_BIT1)
   	   	   	{
   	   	   	    gWorkmode = MODE_HEATE_OVER_CURRENT;
   	   	   	}
   	   	   	else
   	   	   	{
   	   	   	   	gWorkmode = MODE_NONE;
   	   	   	}
   	   	}
   	   	else if((px1kdata0 & DEF_SET_BIT0))
   	   	{
   	   	   	gWorkmode = MODE_HEATE_POWER_LOW;
   	   	}
   	   	else 
   	   	{
   	   	   	if(led_smoking == 0)
   	   	   	{
   	   	   	   	gWorkmode = MODE_NONE;
   	   	   	}
   	   	}
   	   	// if(ShutDown_Flag){
   	   	//     	   	gWorkmode = MODE_HEATE_POWER_LOW;
   	   	//     	}
   	
   	   	 if(gWorkmode != MODE_NONE) 
   	   	 {
   	   	   	glastWorkmode = gWorkmode;
   	   	   	sleepcount = 0;
   	   	   	if(gWorkmode != MODE_SMOKE) 
   	   	   	{
   	   	   	   	smoke_act_stop();      	   	   	   
   	   	   	}  
   	   	 }
 
   	   	switch(gWorkmode)
   	   	{
   	   	   	case MODE_NONE:
   	   	   	   	 clr_breatheduty();

   	   	   	   	 if(sleepcount > 15000)//空闲模式3s休眠
   	   	   	   	 {
   	   	   	   	   	LCD_OFF();
   	   	   	   	   	// getPowerPersent();
   	   	   	   	   	reg_update_4m_ctl = 0x08;
   	   	   	   	   	px2000_write_reg(0x1c,reg_update_4m_ctl);  	   	   	   	
   	   	   	   	   	GIE =0;
   	   	   	   	   	KBIF = 0;
   	   	   	   	   	INIT_GPIO();
   	   	   	   	   	//LVDCR = 0x00;
   	   	   	   	   	ADEN = 0;
   	   	   	   	   	ADCR1 = 0;
   	   	   	   	   	Stop();    	   	   	   	   	
   	   	   	   	   	adcInit();
   	   	   	   	   	px1000_init();
   	   	   	   	   	//LVD_SET();
   	   	   	   	   	canReadPx1kFlag = 1;
   	   	   	   	   	sleepcount = 0;
   	   	   	   	   	GIE = 1;

   	   	   	   	 }
   	   	   	   	 else if(glastWorkmode == MODE_SMOKE && Shock_Flag){
   	   	   	   	   	lcd_smoke();
   	   	   	   	   	lcd_on_2s_flag = 0;
   	   	   	   	   	sleepcount = 0;
   	   	   	   	 }
   	   	   	   	 else if((sleepcount < 10000) && (lcd_on_2s_flag == 1))	 
   	   	   	   	 {
   	   	   	   	   	lcd_power_oil(0x03);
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
   	   	   	   	   	// getPowerPersent();
   	   	   	   	 }
   	   	   	break;   

   	   	   	case MODE_SMOKE:
   	   	   	   	/*
   	   	   	   	if(glastWorkmode != MODE_SMOKE)
   	   	   	   	{
   	   	   	   	   	 getPowerPersent();
   	   	   	   	}
   	   	   	   	*/
   	   	   	   	// lcd_power_oil(0x03);
   	   	   	   	lcd_smoke();
   	   	   	   	

   	   	   	   	if(oil_time >= 2400){
   	   	   	   	   	smoke_act_stop(); 
   	   	   	   	   	gWorkmode = MODE_NONE;
   	   	   	   	   	glastWorkmode = MODE_HEATE_POWER_LOW;

   	   	   	   	   	power_persent = 0;
   	   	   	   	   	power_persent1 = 0x3f;
   	   	   	   	   	power_persent10 = 0x3f;
   	   	   	   	   	oil_persent = 0;
   	   	   	   	   	oil_persent1 = 0x00;
   	   	   	   	   	oil_time = 2401;
   	   	   	   	   	shock_times(10);
   	   	   	   	   	lcd_on_2s_flag = 1;
   	   	   	   	   	sleepcount = 0;
   	   	   	   	   	
   	   	   	   	   	// led_smoking = 1;
   	   	   	   	}else if(smoke_timeout_200us > 40000)  //8s
   	   	   	   	{   
   	   	   	   	   	smoke_act_stop();  
   	   	   	   	   	gWorkmode = MODE_NONE;
   	   	   	   	   	glastWorkmode = MODE_HEATE_OVER_TIME;  	   	   	   
   	   	   	   	   	shock_times(2);
   	   	   	   	   	sleepcount = 0;
   	   	   	   	}

   	   	   	   	if(ledcount_100us >= 600)
   	   	   	   	{
   	   	   	   	   	// getPowerPersent();
   	   	   	   	   	px2000_write_reg(0x1c,0x0c);
   	   	   	   	   	px1k_abnormal_rst_check();
   	   	   	   	}
   	   	   	   	
   	   	   	   	lcd_on_2s_flag = 1;
   	   	   	   	//  if(o)
   	   	   	break;

   	   	   	case MODE_HEATE_POWER_LOW:
   	   	   	   	power_persent = 0;
   	   	   	   	power_persent1 = 0x3f;
   	   	   	   	power_persent10 = 0x3f;
   	   	   	   	oil_persent = 0;
   	   	   	   	oil_persent1 = 0x00;
   	   	   	   	oil_time = 2401;
   	   	   	   	shock_times(10);
   	   	   	   	lcd_on_2s_flag = 1;
   	   	   	break;

   	   	   	case MODE_HEATE_OVER_CURRENT:
   	   	   	case MODE_HEATE_SHORT_CIRCUIT:
   	   	   	   	shock_times(3);
   	   	   	   	lcd_on_2s_flag = 0;
   	   	   	   	canReadPx1kFlag = 1;  
   	   	   	break;

   	   	   	//default:

   	   	}

   	   	if(heat_200us >= 5000)  //1s 5000
   	   	{
   	   	   	heat_200us = 0;
   	   	   	oil_time++;
   	   	   	// smoking_time++;

   	   	   	if(oil_time < 2400){
   	   	   	   	// oil_persent = (2400-oil_time)/800 + 1;
   	   	   	   	power_persent = 100 - oil_time / 24;
   	   	   	   	// if(poewr)
				if(power_persent > 66){
					oil_persent = 3;
				}else if(power_persent > 33){
					oil_persent = 2;
				}else if(power_persent > 0){
					oil_persent = 1;
				}else{
					oil_persent = 0;
				}
   	   	   	}else{
   	   	   	   	oil_time = 2401;
   	   	   	   	ShutDown_Flag = 1;
   	   	   	   	power_persent = 0;  //油电匹配--新增；
   	   	   	   	oil_persent = 0;
   	   	   	   	oil_persent1 = 0x00;
   	   	   	   	
   	   	   	}
			

   	   	   	oil_persent1 = CodeOildisplay[oil_persent];
			if(power_persent == 100){
				power_persent1 = 0x6F;
				power_persent10 = 0x6F;
			}else{
				u8 temp_persent;
				temp_persent = power_persent;
				power_persent10 = 0;
				while(temp_persent > 9)
				{
					temp_persent = temp_persent - 10; 
					power_persent10++;
				}
				power_persent1 = Codedisplay[temp_persent];
				power_persent10 = Codedisplay[power_persent10];
			}
   	   	   	

   	   	   	// if (oil_persent) // total =2400s=1200口=4800*0.5s
   	   	   	// {
   	   	   	//     	if(oil_time >= 800){
   	   	   	// 	   	oil_persent--;
   	   	   	// 	   	oil_time = 0;
   	   	   	// 	}

   	   	   	   	
   	   	   	// 	if(power_persent > 1){
   	   	   	// 	   	power_persent = 33*oil_persent - oil_time % 24;
   	   	   	// 	}
   	   	   	   	
   	   	   	// 	u8 temp_persent;
   	   	   	// 	temp_persent = power_persent;
   	   	   	// 	power_persent10 = 0;
   	   	   	// 	while(temp_persent > 9)
   	   	   	// 	{
   	   	   	// 	   	temp_persent = temp_persent - 10; 
   	   	   	// 	   	power_persent10++;
   	   	   	// 	}
   	   	   	// 	power_persent1 = Codedisplay[temp_persent];
   	   	   	// 	power_persent10 = Codedisplay[power_persent10];
   	   	   	//     	// if ((oil_time >= 800) && (oil_persent == 3)) // 800
   	   	   	//     	// {
   	   	   	   	   	   	
   	   	   	//     	//     	oil_time = 0;
   	   	   	//     	// }
   	   	   	//     	// else if ((oil_time >= 800) && (oil_persent == 2)) // 800
   	   	   	//     	// {
   	   	   	//     	//     	oil_persent--;
   	   	   	//     	//     	oil_time = 0;
   	   	   	//     	// }
   	   	   	//     	// else if ((oil_time >= 800) && ((oil_persent == 1))) // 800
   	   	   	//     	// {
   	   	   	//     	//     	oil_persent--;
   	   	   	//     	//     	oil_time = 0;
   	   	   	   	   	
   	   	   	//     	// }
   	   	   	// 	// else if((oil_time >= 40) && ((oil_persent == 0)))//20s
   	   	   	// 	// {
   	   	   	// 	// 	ShutDown_Flag = 1;
   	   	   	// 	// }

   	   	   	// }
   	   	   	// else{
   	   	   	// 	ShutDown_Flag = 1;
   	   	   	// 	power_persent = 0;  //油电匹配--新增；
   	   	   	// 	oil_persent1 = 0x00;
   	   	   	// }

   	   	   	// oil_persent1 = CodeOildisplay[oil_persent];
   	   	}
   	}
}


