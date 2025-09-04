#ifndef _I2C_H
#define _I2C_H

#include "Define.h"
#include "Global.h"

#define I2C_SCL_PIN        	   	P10D 
#define I2C_SDA_PIN        	   	P22D 
#define I2C_SCL_PINOE        	P10OE 
#define I2C_SDA_PINOE        	P22OE 

#define I2C_SCL_High() 	   	   	I2C_SCL_PIN = 1
#define I2C_SCL_Low()  	   	   	I2C_SCL_PIN = 0

#define I2C_SDA_High() 	   	   	I2C_SDA_PIN = 1
#define I2C_SDA_Low()  	   	   	I2C_SDA_PIN = 0

#define I2C_SDA_READ()          I2C_SDA_PIN

#define I2C_NOACK     1
#define	I2C_ACK       0

#define DEV_SELECT_W   0x00
#define DEV_SELECT_R   0x01


void I2C_Start(void);
void I2C_Stop(void);
uint8_t I2C_GetAck(void);
void I2C_PutAck(uint8_t Ack);
uint8_t I2C_WriteByte(uint8_t Data);
uint8_t I2C_ReadByte(uint8_t Ack);

void detectIIC(void);
void UnlockIIC(void);
#endif


