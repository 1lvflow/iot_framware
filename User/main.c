/********************************************************************
* File: main.c
* Description: WF24-TCP Protocol Application
***********************************************************************/
/*
 Name:    TCP
 Created: 2024/8/21 
 Author:  WAM
*/
#include "main.h"
#include "misc.h"
#include "common/iot_msg.h"
#include "API/LED.h"
#include "common/iot_net.h"

/**
 *  接收缓存区域
 */

static struct NetPacket net_packet;

struct Light ledControl;

static void manageLedControl(UINT8* payload) {
    memcpy(&ledControl, payload, sizeof(ledControl));
    // 控制 RGB LED
    LED_RGB_Control(ledControl.red, ledControl.blue, ledControl.green);
}

/**
 * 处理收到服务端数据
 * @param base_prefix
 */
void commandDownWork(UINT8* receive_data, UINT16 data_length) {
    // Copy first 8 bytes to command (UINT64)
    memcpy(&net_packet.command, receive_data, sizeof(UINT64));
    // Set payload to point to data starting from byte 8
    net_packet.payload = receive_data + 8;
    switch (net_packet.command) {
    case 6: {
        manageLedControl(net_packet.payload);
    }
    default:
        break;
    }
}


static void updateStatus(void) {
    iot_protocol_send_data(DEVICE_ID, 6, (UINT8*)&ledControl, sizeof(ledControl));
}

int main() {
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); //Set interrupt priority group

    USART2_Config(115200);
    USART1_Config(115200);
    LED_MQTT_Init(); // 初始化MQTT LED (A6引脚)
    LED_RGB_Init(); // 初始化RGB LED
    printf("power on \r\n");
    // 初始化协议层
    iot_net_init(send_data, SEND_DATA_LENGTH);
    // 注册消息回调函数
    iot_net_register_callback(&commandDownWork); // 暂时使用NULL，后续可以实现具体的回调
    // 连接MQTT服务器
    iot_net_connect_mqtt(WIFI_SSID, WIFI_PWD, SUB_DEVICE_TOPIC,MQTT_HOST_PORT);

    // MQTT连接成功后，点亮LED
    LED_MQTT_Control(1);

    while (1) {
        printf("red=%d,blue=%d,green=%d \n", ledControl.red, ledControl.blue, ledControl.green);
        printf("\r\n");
        delay_ms(1000);
        updateStatus();
    }
}
