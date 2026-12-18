#include "mc32-common.h"
#include "MC9989.h"
#include "Define.h"
#include "Global.h"
#include "timer.h"
#include "Display.h"
/******************************************************************************/
u8 abuf;
u8 statusbuf;
// u8 usb_in_flag;
// u8 usb_in_status;
u8 key_mi_status;
u8 key_k1_status;
u8 smoke_status;
u16 ledcount_200us;
/******************************************************************************/
void int_isr(void) __interrupt;
/******************************************************************************/

void int_isr(void) __interrupt
{
__asm
    movra _abuf
    swapar _PFLAG
    movra _statusbuf
__endasm;
    if (T3IF && T3IE) // 1us
    {
        T3IF = 0;
   	   	ledcount_100us++;
        ledcount_200us++;
   	   	// ledrefreshflag = 1;
   	   	if(gWorkmode == MODE_NONE)
   	   	{
           	sleepcount++;
   	   	}
   	   	else 
   	   	{
   	   	   	sleepcount = 0;
   	   	}

        if(MODE_SMOKE == gWorkmode)
          {
            heat_200us++;
            smoke_timeout_200us++;
            }
        DisplayScanService();
    }

   if (KBIE & KBIF)  
   	{
   	  KBIF = 0;
          if(KEY_MI == 1 && key_mi_status == 0)//咪头吸烟开始
          {
            key_mi_startflag = 1;
            key_mi_status = 1;
            
          }	           	 
          else if(KEY_MI == 0 && key_mi_status == 1)//咪头吸烟结束
          {
            key_mi_stopflag = 1;
            key_mi_status = 0;
          }
   	}

__asm
    swapar _statusbuf
    movra _PFLAG
    swapr _abuf
    swapar _abuf
__endasm;
}