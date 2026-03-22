#ifndef _LED_H_
#define _LED_H_
#include "sys.h"


// MQTT LED定义（A6引脚）
#define   LED_MQTT_RCC   RCC_APB2Periph_GPIOA
#define   LED_MQTT_PORT  GPIOA
#define   LED_MQTT_PIN   GPIO_Pin_6

// RGB LED定义
#define   LED_RED_RCC    RCC_APB2Periph_GPIOA
#define   LED_RED_PORT   GPIOA
#define   LED_RED_PIN    GPIO_Pin_12

#define   LED_BLUE_RCC   RCC_APB2Periph_GPIOB
#define   LED_BLUE_PORT  GPIOB
#define   LED_BLUE_PIN   GPIO_Pin_3

#define   LED_GREEN_RCC  RCC_APB2Periph_GPIOA
#define   LED_GREEN_PORT GPIOA
#define   LED_GREEN_PIN  GPIO_Pin_15


void LED_MQTT_Init(void);
void LED_MQTT_Control(uint8_t state);
void LED_RGB_Init(void);
void LED_Red_Control(uint8_t state);
void LED_Blue_Control(uint8_t state);
void LED_Green_Control(uint8_t state);
void LED_RGB_Control(uint8_t red, uint8_t blue, uint8_t green);

#endif
