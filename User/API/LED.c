#include <stm32f10x_gpio.h>
#include <stm32f10x_rcc.h>

#include "led.h"


/**
 * @brief  MQTT LED初始化 (A6引脚)
 * @param  无
 * @retval 无
 */
void LED_MQTT_Init(void)
{
    // 使能GPIOA时钟
    RCC_APB2PeriphClockCmd(LED_MQTT_RCC, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = LED_MQTT_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED_MQTT_PORT, &GPIO_InitStructure);
    
    // 初始状态：低电平
    GPIO_ResetBits(LED_MQTT_PORT, LED_MQTT_PIN);
}

/**
 * @brief  MQTT LED控制函数
 * @param  state: 0=关闭, 1=打开
 * @retval 无
 */
void LED_MQTT_Control(uint8_t state)
{
    if (state == 1)
    {
        GPIO_SetBits(LED_MQTT_PORT, LED_MQTT_PIN);
    }
    else
    {
        GPIO_ResetBits(LED_MQTT_PORT, LED_MQTT_PIN);
    }
}
