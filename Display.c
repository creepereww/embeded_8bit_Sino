/******************************************************************************
******************************************************************************/
#include "mc32-common.h"
//#include "MC32F7361.h"
#include "MC9989.h"
#include "Display.h"
/*************变量定义*********************************/
u8 Dis_SEGData1,Dis_SEGData2;//数码管两位COM数据
u8 Dis_SEGData3;//闪电,百分比
u8 Dis_SEGData4;//油量灯

u8 SEG_Cnt;//轮巡扫描
//数码管真值表0~9~10
const u8 Codedisplay[11]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0xBF};
const u8 CodeOildisplay[4]={0x00, 0x04, 0x06, 0x07};
//const u8 Codedisplay[10]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x06};

/**************************************************
;  *    @Function Name       : DisplayScanService()
;  *    @Description         : 数码管扫描
;  ***********************************************/
void DisplayScanService(void)      	  
{   
   	__asm
   	BCLR   	P_SMG_PIN1_C
   	BCLR   	P_SMG_PIN2_C
   	BCLR   	P_SMG_PIN3_C
   	BCLR   	P_SMG_PIN4_C   	
   	BCLR   	P_SMG_PIN5_C
   	BCLR   	P_SMG_PIN6_C
   	INCR   _SEG_Cnt
   	MOVAR  _SEG_Cnt
   	ADDRA  PCL
   	NOP
   	GOTO  _DisplayServiceSEG0
   	GOTO  _DisplayServiceSEG1
   	GOTO  _DisplayServiceSEG2
   	GOTO  _DisplayServiceSEG3
   	GOTO  _DisplayServiceSEG4
   	GOTO  _DisplayServiceSEG5
   	GOTO  _DisplayServiceSEG6
   	GOTO  _DisplayServiceSEG7
   	GOTO  _DisplayServiceSEG8
   	GOTO  _DisplayServiceSEG9
   	GOTO  _DisplayServiceSEG10
   	GOTO  _DisplayServiceSEG11
   	GOTO  _DisplayServiceSEG12
    GOTO  _DisplayServiceSEG13
   	GOTO  _DisplayServiceSEG14
   	GOTO  _DisplayServiceSEG15
   	GOTO  _DisplayServiceSEG16
   	GOTO  _DisplayServiceSEG17
   	GOTO  _DisplayServiceSEG18

//============================================
//;SEG数码管           	   	
_DisplayServiceSEG0:   	
   	JBSET  	_Dis_SEGData1,0    	   	
   	GOTO    _DisplayServiceBack
   	BSET   	P_SMG_PIN2_C
   	BSET   	P_SMG_PIN1_C   	   	
   	BSET    P_SMG_PIN2
   	BCLR    P_SMG_PIN1 	
   	GOTO   	_DisplayServiceBack    	   	
_DisplayServiceSEG1:
   	JBSET  	_Dis_SEGData1,1	   	 
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN3_C
   	BSET   	P_SMG_PIN1_C   	
   	BSET       	P_SMG_PIN3
   	BCLR       	P_SMG_PIN1 	   	
   	GOTO   	_DisplayServiceBack 
_DisplayServiceSEG2:
   	JBSET  	_Dis_SEGData1,2    	   	 
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN4_C
   	BSET   	P_SMG_PIN1_C   	
   	BSET   	P_SMG_PIN4
   	BCLR   	P_SMG_PIN1 	
   	GOTO   	_DisplayServiceBack 
_DisplayServiceSEG3:
   	JBSET  	_Dis_SEGData1,3    	   	 
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN5_C
   	BSET   	P_SMG_PIN1_C   	
   	BSET   	P_SMG_PIN5
   	BCLR   	P_SMG_PIN1 	
   	GOTO   	_DisplayServiceBack    	
_DisplayServiceSEG4:
   	JBSET  	_Dis_SEGData1,4    	       
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN6_C
   	BSET   	P_SMG_PIN1_C   	
   	BSET   	P_SMG_PIN6
   	BCLR   	P_SMG_PIN1 
   	GOTO   	_DisplayServiceBack 
_DisplayServiceSEG5:
   	JBSET  	_Dis_SEGData1,5    	   	    
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN1_C
   	BSET   	P_SMG_PIN2_C   	
   	BSET   	P_SMG_PIN1 	
   	BCLR   	P_SMG_PIN2 	
   	GOTO   	_DisplayServiceBack    	
_DisplayServiceSEG6:
   	JBSET  	_Dis_SEGData1,6    	       
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN3_C
   	BSET   	P_SMG_PIN2_C   	   	
   	BSET   	P_SMG_PIN3
   	BCLR   	P_SMG_PIN2 	
   	GOTO   	_DisplayServiceBack        	
_DisplayServiceSEG7:
   	JBSET  	_Dis_SEGData2,0	   	
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN4_C
   	BSET   	P_SMG_PIN2_C   	
   	BSET   	P_SMG_PIN4
   	BCLR   	P_SMG_PIN2 	
   	GOTO   	_DisplayServiceBack 
_DisplayServiceSEG8:
   	JBSET  	_Dis_SEGData2,1	   	   	
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN5_C
   	BSET   	P_SMG_PIN2_C   	
   	BSET   	P_SMG_PIN5
   	BCLR   	P_SMG_PIN2 
   	GOTO   	_DisplayServiceBack 
_DisplayServiceSEG9:   	
   	JBSET  	_Dis_SEGData2,2	   	
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN6_C
   	BSET   	P_SMG_PIN2_C   	
   	BSET   	P_SMG_PIN6
   	BCLR   	P_SMG_PIN2
   	GOTO   	_DisplayServiceBack    	   	
_DisplayServiceSEG10:
   	JBSET  	_Dis_SEGData2,3    	 
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN1_C
   	BSET   	P_SMG_PIN3_C   	
   	BSET   	P_SMG_PIN1 	
   	BCLR   	P_SMG_PIN3 	
   	GOTO   	_DisplayServiceBack 
_DisplayServiceSEG11:
   	JBSET  	_Dis_SEGData2,4    	   	 
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN2_C
   	BSET   	P_SMG_PIN3_C   	
   	BSET   	P_SMG_PIN2
   	BCLR   	P_SMG_PIN3 	   	
   	GOTO   	_DisplayServiceBack 
_DisplayServiceSEG12:
   	JBSET  	_Dis_SEGData2,5    	   	 
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN4_C
   	BSET   	P_SMG_PIN3_C   	
   	BSET   	P_SMG_PIN4
   	BCLR   	P_SMG_PIN3
   	GOTO   	_DisplayServiceBack    	
_DisplayServiceSEG13:
   	JBSET  	_Dis_SEGData2,6	   	   
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN5_C
   	BSET   	P_SMG_PIN3_C   	
   	BSET   	P_SMG_PIN5 	
   	BCLR   	P_SMG_PIN3 	   	
   	GOTO   	_DisplayServiceBack   
//delete 14~18;
_DisplayServiceSEG14:
   	JBSET  	_Dis_SEGData3,0	   	   
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN6_C
   	BSET   	P_SMG_PIN3_C   	
   	BSET   	P_SMG_PIN6 	
   	BCLR   	P_SMG_PIN3 	   	
   	GOTO   	_DisplayServiceBack   
_DisplayServiceSEG15:
   	JBSET  	_Dis_SEGData3,1	   	   
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN4_C
   	BSET   	P_SMG_PIN1_C   	
   	BSET   	P_SMG_PIN1 	
   	BCLR   	P_SMG_PIN4 	   	
   	GOTO   	_DisplayServiceBack
// end modify;
_DisplayServiceSEG16:
   	JBSET  	_Dis_SEGData4,0	   	   
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN2_C
   	BSET   	P_SMG_PIN4_C   	
   	BSET   	P_SMG_PIN2 	
   	BCLR   	P_SMG_PIN4 	   	
   	GOTO   	_DisplayServiceBack
_DisplayServiceSEG17:
   	JBSET  	_Dis_SEGData4,1	   	   
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN4_C
   	BSET   	P_SMG_PIN3_C   	
   	BSET   	P_SMG_PIN3 	
   	BCLR   	P_SMG_PIN4 	   	
   	GOTO   	_DisplayServiceBack
 _DisplayServiceSEG18:
	CLRR   	_SEG_Cnt	//最后一个才需要，其它不能有；
   	JBSET  	_Dis_SEGData4,2	   	   
   	GOTO   	_DisplayServiceBack
   	BSET   	P_SMG_PIN5_C
   	BSET   	P_SMG_PIN4_C   	
   	BSET   	P_SMG_PIN5 	
   	BCLR   	P_SMG_PIN4 	   	
   	GOTO   	_DisplayServiceBack
_DisplayServiceBack:
    RETURN
   	__endasm;      	   	
}

/**************************** end of file *********************************************/

