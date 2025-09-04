#include "I2C.h"
#include "timer.h"
/*
static uint8_t lock=0;

void detectIIC(void)
{
    
}

void UnlockIIC(void)
{
    lock = 0;
}
*/
/*void DelayUs(uint32_t us)
{
   	TimeDlySet(IIC_DELAY, us);
   	while(TimeDlyGet(IIC_DELAY) != 0);
}*/
/*
void DelayUs(uint32_t us)
{
   	uint32_t i = us;
   	uint32_t j;
   	while(i--)
   	{  	//j=20;
   	   	//while(j--);
   	}
}
*/
/*
void DelayUs(uint8_t us)
{
   	uint8_t i = us;
   	//uint32_t j;
   	while(i--)
   	{  	//j=20;
   	   	//while(j--);
   	}
}
*/

void I2C_SDA_SetOutput(void)
{
   	I2C_SDA_PINOE = 1;
}

void I2C_SDA_SetInput(void)
{
   	I2C_SDA_PINOE = 0;
}

void I2C_Start(void)
{
   	I2C_SDA_SetOutput();
   	
   	I2C_SDA_High();
   	I2C_SCL_High();
   	//DelayUs(5);
   	I2C_SDA_Low();
   	//DelayUs(6);
   	I2C_SCL_Low();
   	
}

void I2C_Stop(void)
{
   I2C_SDA_SetOutput();

   //I2C_SCL_Low();
   I2C_SDA_Low();
   I2C_SCL_High();
   I2C_SDA_High();
}

uint8_t I2C_GetAck(void)
{
   	uint8_t tempTime=0;

   	I2C_SDA_SetInput();

   	I2C_SDA_High();
   	I2C_SCL_High();

   	while(I2C_SDA_READ())
   	{
   	   	tempTime++;
   	   	if(tempTime>250)
   	   	{
   	   	   	I2C_Stop();
   	   	   	return I2C_NOACK;
   	   	}  	 
   	}
   	I2C_SCL_Low();
   	return I2C_ACK;

}

void I2C_PutAck(uint8_t Ack)
{
   	I2C_SCL_Low();
   	I2C_SDA_SetOutput();
   	if(I2C_ACK == Ack)
   	   	I2C_SDA_Low();
   	else
   	   	I2C_SDA_High();
   	I2C_SCL_High();
   	I2C_SCL_High();
   	//DelayUs(1);
   	I2C_SCL_Low();
}

uint8_t I2C_WriteByte(uint8_t Data)
{  	
   	uint8_t i=0;

   	I2C_SDA_SetOutput();
   	I2C_SCL_Low();//拉低时钟开始数据传输

   	for(i=0;i<8;i++)
   	{
   	   	if((Data&0x80)>0) //0x80  1000 0000
   	   	   	I2C_SDA_High();
   	   	else
   	   	   	I2C_SDA_Low();

   	   	Data<<=1;
   	   	I2C_SCL_High();
   	   	I2C_SCL_High();
   	   	//DelayUs(1); //发送数据
   	   	I2C_SCL_Low();
   	}
   	return (I2C_GetAck()); // NOACK:1 ACK:0
}


uint8_t I2C_ReadByte(uint8_t Ack)
{  	
   uint8_t i=0,receive=0;

   I2C_SDA_SetInput();
   for(i=0;i<8;i++)
   {
   	   	   	I2C_SCL_Low();
   	   	   	//DelayUs(1);
   	   	   	I2C_SCL_High();
   	   	   	receive<<=1;
   	   	   	if(I2C_SDA_READ())
   	   	   	   	 receive++;
   }
   	I2C_PutAck(Ack);

   	return receive;
}






















