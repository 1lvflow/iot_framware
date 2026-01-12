#include "motor.h"
#include <stm32f10x_gpio.h>
#include <stm32f10x_rcc.h>

/**
 * @brief  电机GPIO初始化
 * @param  无
 * @retval 无
 */
void Motor_Config(void)
{
    // 使能GPIOA和GPIOB时钟
    RCC_APB2PeriphClockCmd(MOTOR_GPIO_RCC_ENABLE, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    
    // 配置GPIOA引脚
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    
    // 配置轮子1的引脚 (A12, A11) - 连接L9110s驱动芯片
    GPIO_InitStructure.GPIO_Pin = WHEEL1_PIN1 | WHEEL1_PIN2;
    GPIO_Init(WHEEL1_PORT, &GPIO_InitStructure);
    
    // 配置轮子2的引脚 (B5, B6) - 连接L9110s驱动芯片
    GPIO_InitStructure.GPIO_Pin = WHEEL2_PIN1 | WHEEL2_PIN2;
    GPIO_Init(WHEEL2_PORT, &GPIO_InitStructure);
    
    // 配置轮子3的引脚 (B15, B14) - 连接L9110s驱动芯片
    GPIO_InitStructure.GPIO_Pin = WHEEL3_PIN1 | WHEEL3_PIN2;
    GPIO_Init(WHEEL3_PORT, &GPIO_InitStructure);
    
    // 配置轮子4的引脚 (B13, B12) - 连接L9110s驱动芯片
    GPIO_InitStructure.GPIO_Pin = WHEEL4_PIN1 | WHEEL4_PIN2;
    GPIO_Init(WHEEL4_PORT, &GPIO_InitStructure);
    
    // 初始状态：所有电机停止
    All_Wheels_Stop();
}

/**
 * @brief  控制单个轮子转动方向
 * @param  wheel_num: 轮子编号 (WHEEL1, WHEEL2, WHEEL3, WHEEL4)
 * @param  direction: 转动方向 (WHEEL_FORWARD, WHEEL_REVERSE, WHEEL_STOP)
 * @retval 无
 */
void Wheel_Control(uint8_t wheel_num, uint8_t direction)
{
    switch (wheel_num)
    {
        case WHEEL1:
            if (direction == WHEEL_FORWARD)
            {
                GPIO_SetBits(WHEEL1_PORT, WHEEL1_PIN1);
                GPIO_ResetBits(WHEEL1_PORT, WHEEL1_PIN2);
            }
            else if (direction == WHEEL_REVERSE)
            {
                GPIO_ResetBits(WHEEL1_PORT, WHEEL1_PIN1);
                GPIO_SetBits(WHEEL1_PORT, WHEEL1_PIN2);
            }
            else
            {
                GPIO_ResetBits(WHEEL1_PORT, WHEEL1_PIN1 | WHEEL1_PIN2);
            }
            break;
            
        case WHEEL2:
            if (direction == WHEEL_FORWARD)
            {
                GPIO_SetBits(WHEEL2_PORT, WHEEL2_PIN1);
                GPIO_ResetBits(WHEEL2_PORT, WHEEL2_PIN2);
            }
            else if (direction == WHEEL_REVERSE)
            {
                GPIO_ResetBits(WHEEL2_PORT, WHEEL2_PIN1);
                GPIO_SetBits(WHEEL2_PORT, WHEEL2_PIN2);
            }
            else
            {
                GPIO_ResetBits(WHEEL2_PORT, WHEEL2_PIN1 | WHEEL2_PIN2);
            }
            break;
            
        case WHEEL3:
            if (direction == WHEEL_FORWARD)
            {
                GPIO_SetBits(WHEEL3_PORT, WHEEL3_PIN1);
                GPIO_ResetBits(WHEEL3_PORT, WHEEL3_PIN2);
            }
            else if (direction == WHEEL_REVERSE)
            {
                GPIO_ResetBits(WHEEL3_PORT, WHEEL3_PIN1);
                GPIO_SetBits(WHEEL3_PORT, WHEEL3_PIN2);
            }
            else
            {
                GPIO_ResetBits(WHEEL3_PORT, WHEEL3_PIN1 | WHEEL3_PIN2);
            }
            break;
            
        case WHEEL4:
            if (direction == WHEEL_FORWARD)
            {
                GPIO_SetBits(WHEEL4_PORT, WHEEL4_PIN1);
                GPIO_ResetBits(WHEEL4_PORT, WHEEL4_PIN2);
            }
            else if (direction == WHEEL_REVERSE)
            {
                GPIO_ResetBits(WHEEL4_PORT, WHEEL4_PIN1);
                GPIO_SetBits(WHEEL4_PORT, WHEEL4_PIN2);
            }
            else
            {
                GPIO_ResetBits(WHEEL4_PORT, WHEEL4_PIN1 | WHEEL4_PIN2);
            }
            break;
            
        default:
            break;
    }
}

/**
 * @brief  单个轮子前进
 * @param  wheel_num: 轮子编号
 * @retval 无
 */
void Wheel_Forward(uint8_t wheel_num)
{
    Wheel_Control(wheel_num, WHEEL_FORWARD);
}

/**
 * @brief  单个轮子后退
 * @param  wheel_num: 轮子编号
 * @retval 无
 */
void Wheel_Reverse(uint8_t wheel_num)
{
    Wheel_Control(wheel_num, WHEEL_REVERSE);
}

/**
 * @brief  单个轮子停止
 * @param  wheel_num: 轮子编号
 * @retval 无
 */
void Wheel_Stop(uint8_t wheel_num)
{
    Wheel_Control(wheel_num, WHEEL_STOP);
}

/**
 * @brief  控制所有轮子转动方向
 * @param  direction: 转动方向
 * @retval 无
 */
void All_Wheels_Control(uint8_t direction)
{
    Wheel_Control(WHEEL1, direction);
    Wheel_Control(WHEEL2, direction);
    Wheel_Control(WHEEL3, direction);
    Wheel_Control(WHEEL4, direction);
}

/**
 * @brief  所有轮子前进
 * @param  无
 * @retval 无
 */
void All_Wheels_Forward(void)
{
    All_Wheels_Control(WHEEL_FORWARD);
}

/**
 * @brief  所有轮子后退
 * @param  无
 * @retval 无
 */
void All_Wheels_Reverse(void)
{
    All_Wheels_Control(WHEEL_REVERSE);
}

/**
 * @brief  所有轮子停止
 * @param  无
 * @retval 无
 */
void All_Wheels_Stop(void)
{
    All_Wheels_Control(WHEEL_STOP);
}