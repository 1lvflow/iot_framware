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

#include "misc.h"
#include "iot_msg.h"
#include "motor.h"
#include "LED.h"

#define Control 1
/**
 *  接受缓存区域
 */
static u8 extracted_data[BUFF_MAX];
static uint16_t data_len; // 去除前缀后数据长度
static struct NetPacket net_packet;
static u8 send_data[BUFF_MAX];

static UINT64 deviceId = 1000000011;
char* subTopic = "car_control_";
char* pubTopic = "update";
char base_prefix[50]; // Allocate enough memory for prefix
static bool manage_mqtt_base_msg(char base_prefix[50])
{
    char* data_start = strstr((char*)wifi.BUFF, base_prefix);
    if (data_start != NULL)
    {
        // Calculate base prefix length
        uint16_t base_len = strlen(base_prefix);

        // Find the second comma after base prefix (dynamic number ends here)
        char* second_comma = strchr(data_start + base_len, ',');
        if (second_comma != NULL)
        {
            // Calculate total prefix length (including dynamic number)
            uint16_t prefix_len = second_comma - (char*)data_start + 1;
            data_len = wifi.buff_length - (data_start - (char*)wifi.BUFF) - prefix_len;

            // Print prefix length and data length
            printf("Prefix Length: %d, Data Length: %d\r\n", prefix_len, data_len);

            if (data_len > 0)
            {
                // Extract data to a new byte array
                memcpy(extracted_data, data_start + prefix_len, data_len);
                // Print extracted data
                printf("Extracted Data: ");
                for (uint16_t i = 0; i < data_len; i++)
                {
                    printf("%c", extracted_data[i]);
                }
                printf("\r\n");

                // Print extracted data in hex format
                printf("Extracted HEX: ");
                for (uint16_t i = 0; i < data_len; i++)
                {
                    printf("%02X ", extracted_data[i]);
                }
                printf("\r\n");

                // Copy first 8 bytes to command (UINT64)
                memcpy(&net_packet.command, extracted_data, sizeof(UINT64));

                printf("net_packet command: %llu\r\n", net_packet.command);
                // Set payload to point to data starting from byte 8
                net_packet.payload = extracted_data + 8;
                return true;
            }
        }
    }
}

static void manageCarControl(UINT8* payload)
{
    struct CarControl car_control;
    memcpy(&car_control, payload, sizeof(car_control));

    printf("w1=%d,w2=%d,w3=%d,w4=%d \n", car_control.wheel1, car_control.wheel2, car_control.wheel3,
           car_control.wheel4);
    printf("\r\n");
    Wheel_Control(WHEEL1, car_control.wheel1);
    Wheel_Control(WHEEL2, car_control.wheel2);
    Wheel_Control(WHEEL3, car_control.wheel3);
    Wheel_Control(WHEEL4, car_control.wheel4);
}

/**
 * 处理
 * @param base_prefix
 */
static void commandDownWork(char base_prefix[50])
{
    if (wifi.buff_flag == 1 && CONNECT_FLEG == 1)
    {
        if (strstr((char*)wifi.BUFF, "ERROR=104") == NULL)
        {
            // printf("total_len = %d \n", wifi.buff_length);
            // printf((char*)wifi.BUFF);
            //
            // // Print wifi.BUFF in hex format
            // printf("HEX: ");
            // for (uint16_t i = 0; i < wifi.buff_length; i++)
            // {
            //     printf("%02X ", wifi.BUFF[i]);
            // }
            // printf("\r\n");
            if (manage_mqtt_base_msg(base_prefix))
            {
                switch (net_packet.command)
                {
                case 1:
                    {
                        manageCarControl(net_packet.payload);
                    }
                default:
                    break;
                }
            };
        }

        WIFI_BUFF_MEMSET();
    }
}

static void sendCmd(UINT64 cmmmand,UINT8 * payload,UINT16 length)
{
    struct ClientCmdPre cmdPre;
    cmdPre.command = cmmmand;
    cmdPre.deviceId = deviceId;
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
    printf("send_data=%d", offset);

    // 5. 发送数据
    u8 buf[50];
    sprintf((char*)buf, "AT+MQTTPUBRAW=%s,32,0,0\r\n", pubTopic);
    while (!WIFI_CheckAck((char*)buf, "OK", 2000))
    {
        printf("publish topic err\n");
    }
    WIFI_SEND_DATA(send_data, offset);
}

void updateTemp(void)
{
    // 1秒延时
    delay_ms(1000);

    struct Hygrothermograph hygrothermographl;
    hygrothermographl.temp = 20.7;
    hygrothermographl.humidity = 2.5;

    sendCmd(4, (UINT8*)&hygrothermographl, sizeof(hygrothermographl));
}

int main()
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); //Set interrupt priority group

    USART2_Config(115200);
    USART1_Config(115200);
    Motor_Config();
    LED_MQTT_Init(); // 初始化MQTT LED (A6引脚)
    printf("power on \r\n");
    sprintf(base_prefix, "+MQTTSUBRECV:%s%llu,", subTopic, deviceId);
    printf(base_prefix);
    // CONNECT_TO_TCP("ASUS_2G","12345678900abDEF");

    CONNECT_TO_MQTT("ASUS_2G", "12345678900abDEF", subTopic);


    // MQTT连接成功后，点亮LED
    LED_MQTT_Control(1);


    while (1)
    {
        commandDownWork(base_prefix);
        updateTemp();
    }
}
