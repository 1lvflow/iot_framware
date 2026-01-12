#ifndef _LED_H_
#define _LED_H_
#include "sys.h"


// MQTT LED定义（A6引脚）
#define   LED_MQTT_RCC   RCC_APB2Periph_GPIOA
#define   LED_MQTT_PORT  GPIOA
#define   LED_MQTT_PIN   GPIO_Pin_6


void LED_MQTT_Init(void);
void LED_MQTT_Control(uint8_t state);

#endif
