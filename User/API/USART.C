#include "USART.H"

#include <misc.h>
#include <stm32f10x_gpio.h>
#include <stm32f10x_rcc.h>
#include <stm32f10x_usart.h>
struct WIFI wifi;

void WIFI_BUFF_MEMSET(void) {
    memset(wifi.BUFF, 0,BUFF_MAX);
    wifi.buff_flag = 0;
    wifi.buff_length = 0;
}

/**
 * wifi
 * @param bound
 */
void USART1_Config(u32 bound) {
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;


    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);


    //USART1_TX   GPIOA.9 (default USART1_TX pin)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    //USART1_RX      GPIOA.10 (default USART1_RX pin)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    //Usart1 NVIC ����
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    //USART ��ʼ������
    USART_InitStructure.USART_BaudRate = bound;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART1, &USART_InitStructure);

    USART_ITConfig(USART1,USART_IT_RXNE, ENABLE);
    USART_ITConfig(USART1,USART_IT_IDLE, ENABLE);

    USART_Cmd(USART1, ENABLE);
}

//Debug
void USART2_Config(u32 bound) {
    /* GPIO�˿����� */
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE); /* ʹ��USART2��GPIOAʱ�� */

    /* PA2 TXD2 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* PA3 RXD2 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);


    /* USART ��ʼ������ */
    USART_InitStructure.USART_BaudRate = bound; /* ���ڲ����� */
    USART_InitStructure.USART_WordLength = USART_WordLength_8b; /* �ֳ�Ϊ8λ���ݸ�ʽ */
    USART_InitStructure.USART_StopBits = USART_StopBits_1; /* һ��ֹͣλ */
    USART_InitStructure.USART_Parity = USART_Parity_No; /* ����żУ��λ */
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; /* ��Ӳ������������ */
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx; /* �շ�ģʽ */
    USART_Init(USART2, &USART_InitStructure); /* ��ʼ������1 */

    USART_Cmd(USART2, ENABLE); /* ʹ�ܴ��� 2 */
}


void USART1_IRQHandler(void) {
    // �����жϵ�ʱ���ռ����ݰ�

    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) {
        USART_ClearITPendingBit(USART1, USART_IT_RXNE); //ֻUSART_ReceiveDataҲ����

        wifi.BUFF[wifi.buff_length] = USART_ReceiveData(USART1);
        extern void wifiCallback(u8* buff, u16 length);


        if (wifi.buff_length >= 1 && wifi.BUFF[wifi.buff_length] == '\n' && wifi.BUFF[wifi.buff_length - 1] == '\r') {
            // 走回调函数，并且需要
            wifi.buff_flag = 1;
            wifiCallback(wifi.BUFF, wifi.buff_length);

            WIFI_BUFF_MEMSET();
        }
        else if (wifi.buff_length >= BUFF_MAX) {
            // 走回调
            wifi.buff_flag = 1;
            wifiCallback(wifi.BUFF, wifi.buff_length);

            WIFI_BUFF_MEMSET();
        }
        else {
            wifi.buff_length++;
        }
    }
    // �����жϵ�ʱ��˵������û�����ˣ��ռ����
    else if (USART_GetFlagStatus(USART1, USART_FLAG_IDLE) != RESET) {
        USART1->DR; //��λ
        wifi.buff_flag = 1;
    }
}


//�ض���C�⺯��printf�����ڣ��ض�����ʹ��printf����
int fputc(int ch, FILE* f) {
    /* ����һ���ֽ����ݵ����� */
    USART_SendData(USART2, (uint8_t)ch);
    while (USART_GetFlagStatus(USART2,USART_FLAG_TXE) == RESET);
    return (ch);
}

/* USART1�ַ������ͺ���*/
void USART1_SEND(u8* data, u16 length) {
    u16 i;
    for (i = 0; i < length; i++) {
        USART_SendData(USART1, data[i]);
        while (USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
    }
}

/* USART2�ַ������ͺ���*/
void USART2_SEND(u8* data, u16 length) {
    u16 i;
    for (i = 0; i < length; i++) {
        USART_SendData(USART2, data[i]);
        while (USART_GetFlagStatus(USART2,USART_FLAG_TXE) == RESET);
    }
}
