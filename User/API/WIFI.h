#ifndef _WIFI_H_
#define _WIFI_H_
#include "sys.h"
#include "USART.h"
#include "Delay.h"
#include "LED.h"
extern struct WIFI wifi;
void WIFI_Config(u8* id,u8 *password);
void WIFI_BUFF_MEMSET(void);
void wifi_rx_Control(void);
void CONNECT_TO_TCP(u8* id,u8 *password);
void CONNECT_TO_MQTT(u8* id,u8 *password,u8 *subTopic);
void WIFI_SEND(char *data);
void WIFI_SEND_DATA(u8* data, u16 length);
uint8_t WIFI_CheckAck(char* src, char* dest, int timeout);
#endif
