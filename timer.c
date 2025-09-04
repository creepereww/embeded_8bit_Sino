#include "timer.h"

unsigned long TimeDly[TimeDlyEnd]; 	
/*
********************************************************************************************************
** Function name:  	   	TimeDlyTick()
** Descriptions:   	   	时钟节拍计数.
** input parameters:    none.
** output parameters:   none.
** Returned value:      none.
********************************************************************************************************
*/
void TimeDlyTick( void )
{
   	unsigned int i;
   	for( i=0; i<TimeDlyEnd; i++ ) 
   	   	if( TimeDly[i] ) --TimeDly[i];
}

/*
********************************************************************************************************
** Function name:  	   	TimeDlySet()
** Descriptions:   	   	设置时钟节拍次数.
** input parameters:    type - 定时类型.
** 	   	   	   	   	   	tickDown - 定时时间.10us
** output parameters:   none.
** Returned value:      none.
********************************************************************************************************
*/
void TimeDlySet( unsigned int type, unsigned long tickDown )
{
   	if( type < TimeDlyEnd ) TimeDly[type]=tickDown;
}


/*
********************************************************************************************************
** Function name:  	   	TimeDlyGet()
** Descriptions:   	   	获得时钟节拍次数.
** input parameters:    type - 定时类型.
** output parameters:   none.
** Returned value:      32位的定时数.
********************************************************************************************************
*/
unsigned long TimeDlyGet( unsigned int type )
{
   	if( type < TimeDlyEnd ) return( TimeDly[type] ); else return(0);
}

   	


