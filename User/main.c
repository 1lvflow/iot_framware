//******************************************************************************
/**
* Company website: http://www.szdx-smart.com/
* Taobao store: https://shop184598174.taobao.com/
******************************************************************************/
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

#include <stdbool.h>
#include <stdlib.h>

#include "misc.h"
#include "iot_msg.h"
#include "motor.h"
#include "LED.h"

#define Control 1
/**
 *  接收缓存区域
 */
static u8 extracted_data[BUFF_MAX];
static uint16_t data_len; // 去除前缀后数据长度
static struct NetPacket net_packet;
/**
 * 发送缓冲区域
 */
static u8 send_data[BUFF_MAX];

// 设备id
#define SUBTOPIC "car_control_"
#define DEVICE_ID 1000000001

// 使用字符串化拼接
#define STRINGIFY(x) #x
#define EXPAND_STRINGIFY(x) STRINGIFY(x)
// 定义的需要接受的topic
#define SUB_DEVICE_TOPIC SUBTOPIC EXPAND_STRINGIFY(DEVICE_ID)

char* pubTopic = "update";
char base_prefix[50];
static int mqtt_error_count = 0; // Allocate enough memory for prefix
static bool manage_mqtt_base_msg(char base_prefix[50]) {
    char* data_start = strstr((char*)wifi.BUFF, base_prefix);
    if (data_start != NULL) {
        // Calculate base prefix length
        uint16_t base_len = strlen(base_prefix);

        // Find the second comma after base prefix (dynamic number ends here)
        char* second_comma = strchr(data_start + base_len, ',');
        if (second_comma != NULL) {
            // Calculate total prefix length (including dynamic number)
            uint16_t prefix_len = second_comma - (char*)data_start + 1;
            data_len = wifi.buff_length - (data_start - (char*)wifi.BUFF) - prefix_len;

            // Print prefix length and data length
            // printf("Prefix Length: %d, Data Length: %d\r\n", prefix_len, data_len);

            if (data_len > 0) {
                // Extract data to a new byte array
                memcpy(extracted_data, data_start + prefix_len, data_len);
                // Copy first 8 bytes to command (UINT64)
                memcpy(&net_packet.command, extracted_data, sizeof(UINT64));
                // Set payload to point to data starting from byte 8
                net_packet.payload = extracted_data + 8;
                return true;
            }
        }
    }
}

struct CarControl car_control;

static void manageCarControl(UINT8* payload) {
    memcpy(&car_control, payload, sizeof(car_control));

    Wheel_Control(WHEEL1, car_control.wheel1);
    Wheel_Control(WHEEL2, car_control.wheel2);
    Wheel_Control(WHEEL3, car_control.wheel3);
    Wheel_Control(WHEEL4, car_control.wheel4);
}

/**
 * 处理
 * @param base_prefix
 */
void commandDownWork() {
    if (wifi.buff_flag == 1) {
        // printf("command %s down work\n",net_packet.command);
        // printf((char*)wifi.BUFF);
        if (strstr((char*)wifi.BUFF, "ERROR=104") == NULL) {
            if (manage_mqtt_base_msg(base_prefix)) {
                switch (net_packet.command) {
                case 1: {
                    manageCarControl(net_packet.payload);
                }
                default:
                    break;
                }
            };
        }
    }
}


static void sendCmd(UINT64 cmmmand, UINT8* payload, UINT16 length) {
    struct ClientCmdPre cmdPre;
    cmdPre.command = cmmmand;
    cmdPre.deviceId = DEVICE_ID;
    // 1. 清空数组
    memset(send_data, 0, sizeof(send_data));
    // 2. 复制cmdPre到数组
    uint16_t offset = 0;
    memcpy(send_data + offset, &cmdPre, sizeof(cmdPre));
    offset += sizeof(cmdPre);
    // 3. 将hygrothermographl追加到数组后
    memcpy(send_data + offset, payload, length);
    offset += length;
    // 4. 追加\r\n
    send_data[offset++] = '\r';
    send_data[offset++] = '\n';

    printf("send %d\n", offset);


    // 5. 发送数据
    u8 buf[50];
    sprintf((char*)buf, "AT+MQTTPUBRAW=%s,32,0,0\r\n", pubTopic);
    while (!WIFI_CheckAck((char*)buf, "OK", 2000)) {
        printf("publish topic err\n");
        mqtt_error_count++;
        if (mqtt_error_count >= 3) {
            CONNECT_TO_MQTT("ASUS_2G", "12345678900abDEF", SUB_DEVICE_TOPIC);
            LED_MQTT_Control(1);
            mqtt_error_count = 0;
        }
    }
    WIFI_SEND_DATA(send_data, offset);
}

void updateTemp(void) {
    struct Hygrothermograph hygrothermographl;
    hygrothermographl.temp = 18.7 + (rand() % 40) / 10.0;
    hygrothermographl.humidity = 1.5 + (rand() % 20) / 10.0;
    hygrothermographl.light = 45 + rand() % 20;

    sendCmd(4, (UINT8*)&hygrothermographl, sizeof(hygrothermographl));
}

int main() {
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); //Set interrupt priority group

    USART2_Config(115200);
    USART1_Config(115200);
    Motor_Config();
    LED_MQTT_Init(); // 初始化MQTT LED (A6引脚)
    printf("power on \r\n");
    sprintf(base_prefix, "+MQTTSUBRECV:%s,", SUB_DEVICE_TOPIC);
    printf(base_prefix);


    CONNECT_TO_MQTT("ASUS_2G", "12345678900abDEF", SUB_DEVICE_TOPIC);


    // MQTT连接成功后，点亮LED
    LED_MQTT_Control(1);

    while (1) {
        printf("w1=%d,w2=%d,w3=%d,w4=%d \n", car_control.wheel1, car_control.wheel2, car_control.wheel3,
               car_control.wheel4);
        printf("\r\n");
        delay_ms(1000);
        // updateTemp();
    }
}
