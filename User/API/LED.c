#include <stm32f10x_gpio.h>
#include <stm32f10x_rcc.h>

#include "led.h"


/**
 * @brief  MQTT LED初始化 (A6引脚)
 * @param  无
 * @retval 无
 */
void LED_MQTT_Init(void) {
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
void LED_MQTT_Control(uint8_t state) {
    if (state == 1) {
        GPIO_SetBits(LED_MQTT_PORT, LED_MQTT_PIN);
    }
    else {
        GPIO_ResetBits(LED_MQTT_PORT, LED_MQTT_PIN);
    }
}

/**
 * @brief  RGB LED初始化
 * @param  无
 * @retval 无
 */
void LED_RGB_Init(void)
{
    // 禁用JTAG功能，释放PA15和PB3引脚
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
    GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
    
    // 使能GPIO时钟
    RCC_APB2PeriphClockCmd(LED_RED_RCC | LED_BLUE_RCC | LED_GREEN_RCC, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    
    // 初始化红色LED
    GPIO_InitStructure.GPIO_Pin = LED_RED_PIN;
    GPIO_Init(LED_RED_PORT, &GPIO_InitStructure);
    
    // 初始化蓝色LED
    GPIO_InitStructure.GPIO_Pin = LED_BLUE_PIN;
    GPIO_Init(LED_BLUE_PORT, &GPIO_InitStructure);
    
    // 初始化绿色LED
    GPIO_InitStructure.GPIO_Pin = LED_GREEN_PIN;
    GPIO_Init(LED_GREEN_PORT, &GPIO_InitStructure);
    
    // 初始状态：所有LED关闭
    GPIO_ResetBits(LED_RED_PORT, LED_RED_PIN);
    GPIO_ResetBits(LED_BLUE_PORT, LED_BLUE_PIN);
    GPIO_ResetBits(LED_GREEN_PORT, LED_GREEN_PIN);
}

/**
 * @brief  红色LED控制函数
 * @param  state: 0=关闭, 1=打开
 * @retval 无
 */
void LED_Red_Control(uint8_t state) {
    if (state == 1) {
        GPIO_SetBits(LED_RED_PORT, LED_RED_PIN); // 上拉3.3V点亮
    }
    else {
        GPIO_ResetBits(LED_RED_PORT, LED_RED_PIN); // 拉低熄灭
    }
}

/**
 * @brief  蓝色LED控制函数
 * @param  state: 0=关闭, 1=打开
 * @retval 无
 */
void LED_Blue_Control(uint8_t state) {
    if (state == 1) {
        GPIO_SetBits(LED_BLUE_PORT, LED_BLUE_PIN); // 上拉3.3V点亮
    }
    else {
        GPIO_ResetBits(LED_BLUE_PORT, LED_BLUE_PIN); // 拉低熄灭
    }
}

/**
 * @brief  绿色LED控制函数
 * @param  state: 0=关闭, 1=打开
 * @retval 无
 */
void LED_Green_Control(uint8_t state) {
    if (state == 1) {
        GPIO_SetBits(LED_GREEN_PORT, LED_GREEN_PIN); // 上拉3.3V点亮
    }
    else {
        GPIO_ResetBits(LED_GREEN_PORT, LED_GREEN_PIN); // 拉低熄灭
    }
}

/**
 * @brief  RGB LED控制函数
 * @param  red: 红色LED状态, blue: 蓝色LED状态, green: 绿色LED状态
 * @retval 无
 */
void LED_RGB_Control(uint8_t red, uint8_t blue, uint8_t green) {
    LED_Red_Control(red);
    LED_Blue_Control(blue);
    LED_Green_Control(green);
}
