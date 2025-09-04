#ifndef __TIMER_H
#define __TIMER_H


// 定时内容枚举类型.
enum {
   	TimeDlyStart,
   	IIC_DELAY,  
   	TimeDlyEnd
}; 	

/*
********************************************************************************************************
** Function name:  	   	TimeDlyTick()
** Descriptions:   	   	时钟节拍计数.
** input parameters:    none.
** output parameters:   none.
** Returned value:      none.
********************************************************************************************************
*/
void TimeDlyTick( void );

/*
********************************************************************************************************
** Function name:  	   	TimeDlySet()
** Descriptions:   	   	设置时钟节拍次数.
** input parameters:    type - 定时类型.
** 	   	   	   	   	   	tickDown - 定时时间.
** output parameters:   none.
** Returned value:      none.
********************************************************************************************************
*/
void TimeDlySet( unsigned int type, unsigned long tickDown );

/*
********************************************************************************************************
** Function name:  	   	TimeDlyGet()
** Descriptions:   	   	获得时钟节拍次数.
** input parameters:    type - 定时类型.
** output parameters:   none.
** Returned value:      32位的定时数.
********************************************************************************************************
*/
unsigned long TimeDlyGet( unsigned int type );


#endif 
