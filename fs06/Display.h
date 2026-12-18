/******************************************************************************
******************************************************************************/
#ifndef _DISPLAY_H
#define _DISPLAY_H

//#include "MC32F7361.h"
#include "MC9989.h"
//#include "user.h"
#include "Define.h"
/* --- 显示I/O定义------------------------
;端口数据寄存器
;P0nD – P0n端口数据位（n=7-0）*/

#define  P_SMG_PIN1    IOP1,2 //
#define  P_SMG_PIN2    IOP1,1 //
#define  P_SMG_PIN3    IOP0,5 //
#define  P_SMG_PIN4    IOP0,4 //
#define  P_SMG_PIN5    IOP0,3 //
#define  P_SMG_PIN6    IOP0,2 //


//#define  P_SMG_PIN1    P12D //
//#define  P_SMG_PIN2    P11D //
//#define  P_SMG_PIN3    P05D //
//#define  P_SMG_PIN4    P04D //
//#define  P_SMG_PIN5    P03D//
//#define  P_SMG_PIN6    P02D //
//



/*;端口方向寄存器
; P0nOE – P0n端口输出使能位（n=7-0） 
; 0：  端口作为输入口，读端口操作将读取端口的输入电平状态； 
; 1：  端口作为输出口，读端口操作将读取端口的数据寄存器值；*/
#define  P_SMG_PIN1_C  OEP1,2//
#define  P_SMG_PIN2_C  OEP1,1//
#define  P_SMG_PIN3_C  OEP0,5//
#define  P_SMG_PIN4_C  OEP0,4//
#define  P_SMG_PIN5_C  OEP0,3//
#define  P_SMG_PIN6_C  OEP0,2//

//#define  P_SMG_PIN1_C  P12OE
//#define  P_SMG_PIN2_C  P11OE
//#define  P_SMG_PIN3_C  P05OE
//#define  P_SMG_PIN4_C  P04OE
//#define  P_SMG_PIN5_C  P03OE
//#define  P_SMG_PIN6_C  P02OE



/*************变量外部声明*********************************/
extern u8 Dis_SEGData1,Dis_SEGData2;//数码管两位COM数据
extern u8 Dis_SEGData3;//烟油外壳显示
extern u8 Dis_SEGData4;//烟油量、充电、电量符号显示
extern u8 SEG_Cnt;//轮巡扫描
extern const u8 Codedisplay[11];
extern const u8 CodeOildisplay[4];


/***************函数外部声明********************************/
//void DisplayCloseAll(void);
void DisplayScanService(void);

#endif
/**************************** end of file *********************************************/


