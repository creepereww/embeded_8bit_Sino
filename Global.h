
#ifndef _Global_
#define _Global_



//-----for adc-------------
extern uint8_t power_persent;
extern uint8_t power_persent1;
extern uint8_t power_persent10;
extern u8 power_full;
extern u8 power_on;
extern u8 smoke_status;
extern u8 lcd_on_2s_flag;

void adcInit(void);
void adcGet(void);
void getPowerPersent(void);



//----for led-------------------
extern uint16_t ledondelay;
extern uint8_t g_ledcycle_cnt;
extern uint8_t g_breatheduty;
extern uint8_t fromlighttodark;
extern u8 modestart;
extern u8 led_smoking;
extern uint16_t shockcount;
extern uint16_t ledcount_100us;
extern uint8_t ledrefreshflag;
extern u8 shockflag;
extern u16 ledcount_200us;
extern u8 count_oilshock;
extern u8 Shock_Flag;
void seg7_shock(uint8_t seg1, uint8_t seg2, uint8_t seg3, uint8_t seg4, u8 times);
void shock_times(uint8_t times);
void lcddisplay(uint8_t seg1, uint8_t seg2, uint8_t seg3, uint8_t seg4);
void LCD_OFF(void);
void lcd_power_oil(uint8_t seg3);
void chargingBlink(void);
void chargefullBlink(void);
void led_powerup(void);
void lcd_smoke(void);




//----for test main-------------------
extern u8 gWorkmode;//??????
extern u8 canReadPx1kFlag;
extern u16 sleepcount;
extern uint8_t key_mi_startflag;
extern uint8_t key_mi_stopflag;
extern uint16_t smoke_timeout_200us;   	   	//-单次吸烟时长

extern u16 heat_200us; 
extern u16 charge_200us;
extern u8 smoking_time;
extern u8 charging_time;
extern u8 canReadAdcFlag;
extern uint8_t oil_persent1;
extern uint8_t oil_persent;
extern uint16_t oil_time;
extern u8 ShutDown_Flag;



//----for interrupt--------------
extern u8 usb_in_flag;
extern u8 usb_in_status;
extern u8 key_mi_status;
extern u8 key_k1_status;


#endif