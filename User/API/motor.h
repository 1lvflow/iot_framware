#ifndef _MOTOR_H_
#define _MOTOR_H_
#include "sys.h"

// 定义轮子编号
#define WHEEL1 0
#define WHEEL2 1
#define WHEEL3 2
#define WHEEL4 3

// 定义GPIO引脚
// 轮子1：A12和A11
#define WHEEL1_PIN1 GPIO_Pin_12
#define WHEEL1_PIN2 GPIO_Pin_11
// 轮子2：B5和B6
#define WHEEL2_PIN1 GPIO_Pin_5
#define WHEEL2_PIN2 GPIO_Pin_6
// 轮子3：B15和B14
#define WHEEL3_PIN1 GPIO_Pin_15
#define WHEEL3_PIN2 GPIO_Pin_14
// 轮子4：B13和B12
#define WHEEL4_PIN1 GPIO_Pin_13
#define WHEEL4_PIN2 GPIO_Pin_12

// 定义GPIO端口
#define WHEEL1_PORT GPIOA
#define WHEEL2_PORT GPIOB
#define WHEEL3_PORT GPIOB
#define WHEEL4_PORT GPIOB

// 定义时钟使能
#define MOTOR_GPIO_RCC_ENABLE (RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB)

// 定义轮子控制状态
#define WHEEL_FORWARD 1
#define WHEEL_REVERSE 2
#define WHEEL_STOP 0

// 函数声明
void Motor_Config(void);
void Wheel_Control(uint8_t wheel_num, uint8_t direction);
void Wheel_Forward(uint8_t wheel_num);
void Wheel_Reverse(uint8_t wheel_num);
void Wheel_Stop(uint8_t wheel_num);
void All_Wheels_Control(uint8_t direction);
void All_Wheels_Forward(void);
void All_Wheels_Reverse(void);
void All_Wheels_Stop(void);

#endif