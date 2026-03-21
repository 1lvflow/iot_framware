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
#include "common/iot_msg.h"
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
#define SUBTOPIC "led_control_"
#define DEVICE_ID 1000000015

// 使用字符串化拼接
#define STRINGIFY(x) #x
#define EXPAND_STRINGIFY(x) STRINGIFY(x)
// 定义的需要接受的topic
#define SUB_DEVICE_TOPIC SUBTOPIC EXPAND_STRINGIFY(DEVICE_ID)

char* pubTopic = "update";
char base_prefix[50];
static int mqtt_error_count = 0; // Allocate enough memory for prefix
/**
 * 处理mqtt 消息
 * @param base_prefix
 * @return
 */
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

struct Light ledControl;

static void manageLedControl(UINT8* payload) {
    memcpy(&ledControl, payload, sizeof(ledControl));
}

/**
 * 处理收到服务端数据
 * @param base_prefix
 */
void commandDownWork() {
    if (wifi.buff_flag == 1) {
        // printf("command %s down work\n",net_packet.command);
        // printf((char*)wifi.BUFF);
        if (strstr((char*)wifi.BUFF, "ERROR=104") == NULL) {
            if (manage_mqtt_base_msg(base_prefix)) {
                switch (net_packet.command) {
                case 6: {
                    manageLedControl(net_packet.payload);
                }
                default:
                    break;
                }
            };
        }
    }
}

/**
 * 发送数据给服务端
 * @param deviceId 设备编号
 * @param cmmmand  命令id
 * @param payload
 * @param length   内容长度
 */
static void sendCmd(UINT64 deviceId, UINT64 cmmmand, UINT8* payload, UINT16 length) {
    struct ClientCmdPre cmdPre;
    cmdPre.deviceId = DEVICE_ID;
    cmdPre.command = cmmmand;
    // 1. 清空数组
    memset(send_data, 0, sizeof(send_data));
    // 2. 复制cmdPre到数组
    uint16_t offset = 0;
    memcpy(send_data + offset, &cmdPre, sizeof(cmdPre));
    offset += sizeof(cmdPre);
    // 3. 将指令内容追加到数组后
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
            CONNECT_TO_MQTT("ASUS_2G", "12345678900abDEF", SUB_DEVICE_TOPIC, "192.168.50.155,1885");
            LED_MQTT_Control(1);
            mqtt_error_count = 0;
        }
    }
    WIFI_SEND_DATA(send_data, offset);
}


int main() {
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); //Set interrupt priority group

    USART2_Config(115200);
    USART1_Config(115200);
    LED_MQTT_Init(); // 初始化MQTT LED (A6引脚)
    printf("power on \r\n");
    sprintf(base_prefix, "+MQTTSUBRECV:%s,", SUB_DEVICE_TOPIC);
    printf(base_prefix);

    CONNECT_TO_MQTT("ASUS_2G", "12345678900abDEF", SUB_DEVICE_TOPIC, "192.168.50.155,1885");

    // MQTT连接成功后，点亮LED
    LED_MQTT_Control(1);

    while (1) {
        printf("\r\n");
        delay_ms(1000);
        // updateTemp();
    }
}
