
#include "main.h"
#include "seg_drv.h"
#include "gpio.h"  // 包含GPIO操作函数（如HAL_GPIO_WritePin）
#include "myDefine.h"  // 包含GPIO定义（如P_SMG_PIN1、P_SMG_PIN1_PORT等）
uint8_t Dis_SEGData1;  
uint8_t Dis_SEGData2;// 油量数码管两位COM数据+油滴(最高位)
uint8_t Dis_SEGData3;  
uint8_t Dis_SEGData4;  // 电量数码管两位COM数据+闪电(最高位)
uint8_t Dis_SEGData5;  // 中间灯带
uint8_t Dis_SEGData6;   //上下灯带
uint8_t Dis_SEGData7;   //功率+中间V


uint8_t SEG_Cnt = 0;       // 轮询扫描计数器


//数码管真值表0~9~10
const uint8_t Codedisplay[11]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0xBF};
const uint8_t CodeOildisplay[4]={0xf8, 0xfc, 0xfe, 0xff};


void led_gpio_init(GPIO_TypeDef  *port, uint16_t pin){
		GPIO_InitTypeDef  GPIO_InitStruct = {0};

//    __HAL_RCC_GPIOA_CLK_ENABLE();
//    __HAL_RCC_GPIOB_CLK_ENABLE();                 
//    __HAL_RCC_GPIOC_CLK_ENABLE();
	
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;           /* pull up */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;  /* The speed is high */

    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);
}

/**************************************************
;  *    @Function Name       : DisplayCloseAll()
;  *    @Description         : 关闭数码管显示
;  ***********************************************/


// static void DisplayCloseAll(void) {
//     HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_RESET);  // 关闭位选1
//     HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_RESET);  // 关闭位选2
//     HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_RESET);  // 关闭位选3
//     HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_RESET);  // 关闭位选4
//     HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_RESET);  // 关闭位选5
//     HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_RESET);  // 关闭位选6
//     HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_RESET);  // 关闭位选7
//     HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_RESET);  // 关闭位选8
// }

/**
  * @brief  数码管扫描服务函数（核心逻辑）
  */
void DisplayScanService(void) {
  //  DisplayCloseAll();  // 关闭所有位选
	 stopledIO();
    
    // 根据SEG_Cnt值执行对应的段选逻辑（原汇编的GOTO跳转表）
    switch (SEG_Cnt) {
        case 0:  // _DisplayServiceSEG0
            if (Dis_SEGData1 & (1 << 0)) {  // JBSET _Dis_SEGData1,0
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_SET);
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_RESET);
            }
            break;
        case 1:  // _DisplayServiceSEG1
            if (Dis_SEGData1 & (1 << 1)) {
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_SET);
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_RESET);
            }
            break;
        case 2: 
            if (Dis_SEGData1 & (1 << 2)) {  // 检查Dis_SEGData1的第3位
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_SET);  // 位选4置高
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_RESET);  // 位选1置低
            }
            break;
        case 3:  
            if (Dis_SEGData1 & (1 << 3)) {  // 检查Dis_SEGData1的第4位
                led_gpio_init(P_SMG_PIN5_PORT, P_SMG_PIN5);
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_SET);  // 位选5置高
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_RESET);  // 位选1置低
            }
            break;
        case 4:  
            if (Dis_SEGData1 & (1 << 4)) {  // 检查Dis_SEGData1的第5位
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_SET);  // 位选6置高
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_RESET);  // 位选1置低
            }
            break;
        case 5: 
            if (Dis_SEGData1 & (1 << 5)) {  // 检查Dis_SEGData1的第6位
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_SET);  // 位选7置高
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_RESET);  // 位选1置低
            }
            break;
        case 6: 
            if (Dis_SEGData1 & (1 << 6)) {  // 检查Dis_SEGData1的第7位

                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_SET);  // 位选8置高
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_RESET);  // 位选1置低
            }
            break;
        case 7:  // _DisplayServiceSEG7
            if (Dis_SEGData1 & (1 << 7)) {  // 检查Dis_SEGData1的第8位
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_SET);  // 位选1置高
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_RESET);  // 位选8置低
            }
            break;
        case 8:  // _DisplayServiceSEG8
            if (Dis_SEGData2 & (1 << 0)) {  // 检查Dis_SEGData2的第1位
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_SET);  // 位选1置高
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_RESET);  // 位选2置低
            }
            break;
        case 9:  // _DisplayServiceSEG9
            if (Dis_SEGData2 & (1 << 1)) {  // 检查Dis_SEGData2的第1位
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_SET);  // 位选3置高
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_RESET);  // 位选2置低
            }
            break;

        // 新增：4高（位选4置高，位选2置低）
        case 10:  // _DisplayServiceSEG10
            if (Dis_SEGData2 & (1 << 2)) {  // 检查Dis_SEGData2的第2位
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_SET);  // 位选4置高
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_RESET);  // 位选2置低
            }
            break;

        // 新增：5高（位选5置高，位选2置低）
        case 11:  // _DisplayServiceSEG11
            if (Dis_SEGData2 & (1 << 3)) {  // 检查Dis_SEGData2的第3位
                led_gpio_init(P_SMG_PIN5_PORT, P_SMG_PIN5);
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_SET);  // 位选5置高
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_RESET);  // 位选2置低
            }
            break;

        // 新增：6高（位选6置高，位选2置低）
        case 12:  // _DisplayServiceSEG12
            if (Dis_SEGData2 & (1 << 4)) {  // 检查Dis_SEGData2的第4位
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_SET);  // 位选6置高
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_RESET);  // 位选2置低
            }
            break;

        // 新增：7高（位选7置高，位选2置低）
        case 13:  // _DisplayServiceSEG13
            if (Dis_SEGData2 & (1 << 5)) {  // 检查Dis_SEGData2的第5位
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_SET);  // 位选7置高
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_RESET);  // 位选2置低
            }
            break;

        // 新增：8高（位选8置高，位选2置低）
        case 14:  // _DisplayServiceSEG14
            if (Dis_SEGData2 & (1 << 6)) {  // 检查Dis_SEGData2的第6位
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_SET);  // 位选8置高
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_RESET);  // 位选2置低
            }
            break;
        case 15:  // 油滴
            if (Dis_SEGData2 & (1 << 7)) {  // 检查Dis_SEGData2的第6位
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_SET);  // 位选2置高
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_RESET);  // 位选8置低
            }
            break;
        case 16:  
            if (Dis_SEGData3 & (1 << 0)) {  
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_SET);  // 位选1置高
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_RESET);  // 位选3置低
            }
            break;
        case 17:  // _DisplayServiceSEG17
            if (Dis_SEGData3 & (1 << 1)) {  // 检查Dis_SEGData3的第1位
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_SET);  // 位选2置高
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_RESET);  // 位选3置低
            }
            break;

        // 新增：4高（位选4置高，3低）
        case 18:  // _DisplayServiceSEG18
            if (Dis_SEGData3 & (1 << 2)) {  // 检查Dis_SEGData3的第2位
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_SET);  // 位选4置高
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_RESET);  // 位选3置低
            }
            break;

        // 新增：5高（位选5置高，3低）
        case 19:  // _DisplayServiceSEG19
            if (Dis_SEGData3 & (1 << 3)) {  // 检查Dis_SEGData3的第3位
                led_gpio_init(P_SMG_PIN5_PORT, P_SMG_PIN5);
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_SET);  // 位选5置高
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_RESET);  // 位选3置低
            }
            break;

        // 新增：6高（位选6置高，3低）
        case 20:  // _DisplayServiceSEG20
            if (Dis_SEGData3 & (1 << 4)) {  // 检查Dis_SEGData3的第4位
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_SET);  // 位选6置高
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_RESET);  // 位选3置低
            }
            break;

        // 新增：7高（位选7置高，3低）
        case 21:  // _DisplayServiceSEG21
            if (Dis_SEGData3 & (1 << 5)) {  // 检查Dis_SEGData3的第5位
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_SET);  // 位选7置高
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_RESET);  // 位选3置低
            }
            break;

        // 新增：8高（位选8置高，3低）
        case 22:  // _DisplayServiceSEG22
            if (Dis_SEGData3 & (1 << 6)) {  // 检查Dis_SEGData3的第6位
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_SET);  // 位选8置高
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_RESET);  // 位选3置低
            }
            break;
        case 23: 
            if (Dis_SEGData3 & (1 << 7)) {  
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_SET);  // 位选3置高
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_RESET);  // 位选8置低
            }
            break;
        case 24:  // _DisplayServiceSEG24
            if (Dis_SEGData4 & (1 << 0)) {  // 检查Dis_SEGData4的第0位
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_SET);  // 位选1置高
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_RESET);  // 位选4置低
            }
            break;

        // 新增：2高（位选2置高，4低）
        case 25:  // _DisplayServiceSEG25
            if (Dis_SEGData4 & (1 << 1)) {  // 检查Dis_SEGData4的第1位
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_SET);  // 位选2置高
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_RESET);  // 位选4置低
            }
            break;

        // 新增：3高（位选3置高，4低）
        case 26:  // _DisplayServiceSEG26
            if (Dis_SEGData4 & (1 << 2)) {  // 检查Dis_SEGData4的第2位
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_SET);  // 位选3置高
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_RESET);  // 位选4置低
            }
            break;

        // 新增：5高（位选5置高，4低）
        case 27:  // _DisplayServiceSEG27
            if (Dis_SEGData4 & (1 << 3)) {  // 检查Dis_SEGData4的第3位
                led_gpio_init(P_SMG_PIN5_PORT, P_SMG_PIN5);
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_SET);  // 位选5置高
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_RESET);  // 位选4置低
            }
            break;

        // 新增：6高（位选6置高，4低）
        case 28:  // _DisplayServiceSEG28
            if (Dis_SEGData4 & (1 << 4)) {  // 检查Dis_SEGData4的第4位
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);

                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_SET);  // 位选6置高
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_RESET);  // 位选4置低
            }
            break;

        // 新增：7高（位选7置高，4低）
        case 29:  // _DisplayServiceSEG29
            if (Dis_SEGData4 & (1 << 5)) {  // 检查Dis_SEGData4的第5位
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_SET);  // 位选7置高
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_RESET);  // 位选4置低
            }
            break;

        // 新增：8高（位选8置高，4低）
        case 30:  // _DisplayServiceSEG30
            if (Dis_SEGData4 & (1 << 6)) {  // 检查Dis_SEGData4的第6位
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_SET);  // 位选8置高
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_RESET);  // 位选4置低
            }
            break;
        case 31:  //电量
            if (Dis_SEGData4 & (1 << 7)) {  // 检查Dis_SEGData4的第7位
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_SET);  // 位选4置高
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_RESET);  // 位选8置低
            }
            break;
        case 32:  // _DisplayServiceSEG32
            if (Dis_SEGData5 & (1 << 0)) {  // 检查Dis_SEGData5的第0位
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_SET);  // 位选7置高
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_RESET);  // 位选6置低
            }
            break;
         case 33:  // _DisplayServiceSEG33
            if (Dis_SEGData5 & (1 << 1)) {  // 检查Dis_SEGData5的第1位
                led_gpio_init(P_SMG_PIN5_PORT, P_SMG_PIN5);
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_SET);  // 位选5置高
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_RESET);  // 位选6置低
            }
            break;

        // 新增：4高，6低（位选4置高，6置低）
        case 34:  // _DisplayServiceSEG34
            if (Dis_SEGData5 & (1 << 2)) {  // 检查Dis_SEGData5的第2位
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_SET);  // 位选4置高
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_RESET);  // 位选6置低
            }
            break;

        // 新增：3高，6低（位选3置高，6置低）
        case 35:  // _DisplayServiceSEG35
            if (Dis_SEGData5 & (1 << 3)) {  // 检查Dis_SEGData5的第3位
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_SET);  // 位选3置高
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_RESET);  // 位选6置低
            }
            break;

        // 新增：6高，8低（位选6置高，8置低）
        case 36:  // _DisplayServiceSEG36
            if (Dis_SEGData5 & (1 << 4)) {  // 检查Dis_SEGData5的第4位
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_SET);  // 位选6置高
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_RESET);  // 位选8置低
            }
            break;

        // 新增：4高，3高，7低（位选4置高，7置低）
        case 37:  // _DisplayServiceSEG37
            if (Dis_SEGData5 & (1 << 5)) {  // 检查Dis_SEGData5的第5位
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_SET);  // 位选4置高
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_RESET);  // 位选7置低
            }
            break;
        case 38:  // _DisplayServiceSEG38
            if (Dis_SEGData5 & (1 << 6)) {  // 检查Dis_SEGData5的第5位
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_SET);  // 位选3置高
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_RESET);  // 位选7置低
            }
            break;
        // 新增：8高，6低（位选8置高，6置低）
        case 39:  // _DisplayServiceSEG39
            if (Dis_SEGData5 & (1 << 7)) {  // 检查Dis_SEGData5的第6位
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_SET);  // 位选8置高
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_RESET);  // 位选6置低
            }
            break;


        // 新增：1高（位选1置高）
        case 40:  // _DisplayServiceSEG41
            if (Dis_SEGData6 & (1 << 0)) {  
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_SET);  // 位选1置高
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_RESET);  // 位选6置低
            }
            break;

        // 新增：2高，6低（位选2置高，6置低）
        case 41:  // _DisplayServiceSEG42
            if (Dis_SEGData6 & (1 << 1)) {  
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_SET);  // 位选1=2置高
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_RESET);  // 位选6置低
            }
            break;

        // 新增：8高，5低（位选8置高，5置低）
        case 42:  // _DisplayServiceSEG43
            if (Dis_SEGData6 & (1 << 2)) {  
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                led_gpio_init(P_SMG_PIN5_PORT, P_SMG_PIN5);
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_SET);  // 位选8置高
                HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_RESET);  // 位选5置低
            }
            break;

        // 新增：5高，8低（位选5置高，8置低）
        case 43:  // _DisplayServiceSEG44
            if (Dis_SEGData6 & (1 << 3)) {  
                led_gpio_init(P_SMG_PIN5_PORT, P_SMG_PIN5);
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_SET);  // 位选5置高
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_RESET);  // 位选8置低
            }
            break;

        // 新增：5高（位选5置高）
        case 44:  // _DisplayServiceSEG45
            if (Dis_SEGData6 & (1 << 4)) {  
                led_gpio_init(P_SMG_PIN5_PORT, P_SMG_PIN5);
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_SET);  // 位选5置高
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_RESET);  // 位选7置低
            }
            break;

        // 新增：6高（位选6置高）
        case 45:  // _DisplayServiceSEG46
            if (Dis_SEGData6 & (1 << 5)) {  
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_SET);  // 位选6置高
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_RESET);  // 位选7置低
            }
            break;

        // 新增：7高（位选7置高）
        case 46:  // _DisplayServiceSEG48
            if (Dis_SEGData6 & (1 << 6)) {  
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_SET);  // 位选7置高
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_RESET);  // 位选8置低
            }
            break;
        // 新增：8高（位选8置高）
        case 47:  // _DisplayServiceSEG50
            if (Dis_SEGData6 & (1 << 7)) {  
                led_gpio_init(P_SMG_PIN8_PORT, P_SMG_PIN8);
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                HAL_GPIO_WritePin(P_SMG_PIN8_PORT, P_SMG_PIN8, GPIO_PIN_SET);  // 位选8置高
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_RESET);  // 位选7置低
            }
            break;
         
            case 48:  // _DisplayServiceSEG48
            if (Dis_SEGData7 & (1 << 0)) {  
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                led_gpio_init(P_SMG_PIN4_PORT, P_SMG_PIN4);
                led_gpio_init(P_SMG_PIN5_PORT, P_SMG_PIN5);

                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_SET);  // 位选1置高
                HAL_GPIO_WritePin(P_SMG_PIN4_PORT, P_SMG_PIN4, GPIO_PIN_SET);  // 位选4置高
                HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_RESET);  // 位选5置低
            }
            break;

        // 新增：2、6高，5低（位选2/6置高，5置低）
        case 49:  // _DisplayServiceSEG49
            if (Dis_SEGData7 & (1 << 1)) {  
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                led_gpio_init(P_SMG_PIN6_PORT, P_SMG_PIN6);
                led_gpio_init(P_SMG_PIN5_PORT, P_SMG_PIN5);
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_SET);  // 位选2置高
                HAL_GPIO_WritePin(P_SMG_PIN6_PORT, P_SMG_PIN6, GPIO_PIN_SET);  // 位选6置高
                HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_RESET);  // 位选5置低
            }
            break;

        // 新增：3、7高，5低（位选3/7置高，5置低）
        case 50:  // _DisplayServiceSEG50
            if (Dis_SEGData7 & (1 << 2)) {  
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                led_gpio_init(P_SMG_PIN3_PORT, P_SMG_PIN3);
                led_gpio_init(P_SMG_PIN5_PORT, P_SMG_PIN5);

                HAL_GPIO_WritePin(P_SMG_PIN3_PORT, P_SMG_PIN3, GPIO_PIN_SET);  // 位选3置高
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_SET);  // 位选7置高
                HAL_GPIO_WritePin(P_SMG_PIN5_PORT, P_SMG_PIN5, GPIO_PIN_RESET);  // 位选5置低
            }
            break;

        // 新增：1、2高，7低（位选1/2置高，7置低）
        case 51:  // _DisplayServiceSEG51
            if (Dis_SEGData7 & (1 << 3)) {  
                led_gpio_init(P_SMG_PIN1_PORT, P_SMG_PIN1);
                led_gpio_init(P_SMG_PIN2_PORT, P_SMG_PIN2);
                led_gpio_init(P_SMG_PIN7_PORT, P_SMG_PIN7);
                HAL_GPIO_WritePin(P_SMG_PIN1_PORT, P_SMG_PIN1, GPIO_PIN_SET);  // 位选1置高
                HAL_GPIO_WritePin(P_SMG_PIN2_PORT, P_SMG_PIN2, GPIO_PIN_SET);  // 位选2置高
                HAL_GPIO_WritePin(P_SMG_PIN7_PORT, P_SMG_PIN7, GPIO_PIN_RESET);  // 位选7置低
            }
            break;

        default:
            break;
    }


        SEG_Cnt++;  // 递增扫描计数器
    if (SEG_Cnt > 51) {  
        SEG_Cnt = 0;
    }
}

