#ifndef _LED_H_
#define _LED_H_
#include "sys.h"
#define   LED_RCC   RCC_APB2Periph_GPIOE
#define   LED_Port  GPIOE
#define   LED_Pin   GPIO_Pin_12 

#define  LED_ON()   GPIO_ResetBits(LED_Port,LED_Pin);
#define  LED_OFF()  GPIO_SetBits(LED_Port,LED_Pin);
void  GPIO_Config(void);

#endif