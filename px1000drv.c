/******************************************************************************

             Copyright (C), 2019-2029, LINKIOT Co., Ltd.

 ******************************************************************************
  File Name     : PX2000drv.c
  Version       : Initial Draft
  Author        : ZGC
  Created       : 2022.3.12
  Last Modified :
  Description   : px2000芯片读写驱动
  Function List :


******************************************************************************/
#include "px1000drv.h"
//#include "timer.h"
#include "i2c.h"
/*----------------------------------------------*
 * external variables                           *
 *----------------------------------------------*/

/*----------------------------------------------*
 * external routine prototypes                  *
 *----------------------------------------------*/

/*----------------------------------------------*
 * internal routine prototypes                  *
 *----------------------------------------------*/

/*----------------------------------------------*
 * project-wide global variables                *
 *----------------------------------------------*/

/*----------------------------------------------*
 * module-wide global variables                 *
 *----------------------------------------------*/
uint8_t pause_10ms_flag;
/*----------------------------------------------*
 * macros                                       *
 *----------------------------------------------*/




/*----------------------------------------------*
 * constants                                    *
 *----------------------------------------------*/

/*----------------------------------------------*
 * routines' implementations                    *
 *----------------------------------------------*/


/*****************************************************************************
 Prototype    : px2000_power_reset
 Description  : PX2000上电复位
 Input        : None
 Output       : None
 Return Value : 
 Calls        : 
 Called By    : 
 
  History        :
  1.Date         : 2022/3/12
    Author       : zgc
    Modification : Created function

*****************************************************************************/
/*
void px2000_write_reg(uint8_t addr, uint8_t *pdata, uint8_t len)
{
    //HAL_I2C_Mem_Write(&hi2c2, PX2000_ADDR, addr, I2C_MEMADD_SIZE_8BIT, pdata, len, 0xff); 
    uint8_t i;
    
    I2C_Start();
    I2C_WriteByte(PX2000_ADDR<<1);
    I2C_WriteByte(addr);
    
    for(i=0; i<len; i++)
    {
        I2C_WriteByte(pdata[i]);
    }   
    I2C_Stop();  
}
*/
void px2000_write_reg(uint8_t addr, uint8_t pdata)
{

    uint8_t i;    
    I2C_Start();
    I2C_WriteByte(PX2000_ADDR<<1);
    I2C_WriteByte(addr);    
    I2C_WriteByte(pdata);
    I2C_Stop();  
}

#if 0
void px2000_write_reg_bit(uint8_t addr, uint8_t data, uint8_t mask)
{
    uint8_t readdata;
    
    px2000_read_reg(addr, &readdata, 1);
    data = data&mask;
    readdata = readdata&(~mask);
    readdata = readdata|data;
    
    px2000_write_reg(addr, &readdata, 1);
}
#endif
/*
void px2000_read_reg(uint8_t addr, uint8_t *pdata, uint8_t len)
{
    //HAL_I2C_Mem_Read(&hi2c2, PX2000_ADDR, addr, I2C_MEMADD_SIZE_8BIT, pdata, len, 0xff);  
    uint8_t i;
    
    I2C_Start();
    I2C_WriteByte((PX2000_ADDR<<1) | 1);   
    I2C_WriteByte(addr);
    
    for(i=0; i<len-1; i++)
    {
        pdata[i] = I2C_ReadByte(I2C_ACK);
    }   
    pdata[i] = I2C_ReadByte(I2C_NOACK);
    I2C_Stop(); 
}
*/

uint8_t px2000_read_reg(uint8_t addr)
{
    uint8_t pdata;    
    I2C_Start();
    I2C_WriteByte((PX2000_ADDR<<1) | 1);   
    I2C_WriteByte(addr);
    pdata = I2C_ReadByte(I2C_NOACK);
    I2C_Stop(); 
   	return pdata;
}

