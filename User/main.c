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

#define Control 1
/**
 * ���ս�����ָ��
 */
static u8 extracted_data[BUFF_MAX];
static uint16_t data_len; // ������ָ���
static struct NetPacket net_packet;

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
    printf("carControl HEX: ");
    UINT8 buf[4] ;
    memcpy(&buf,&car_control,sizeof(car_control));
    for (uint16_t i = 0; i < 4; i++)
    {
        printf("%02X ", buf[i]);
    }
    printf("\r\n");
}

int main()
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); //Set interrupt priority group

    USART2_Config(115200);
    USART1_Config(115200);
    printf("power on \r\n");
    char* subTopic = "car_control_01";
    char base_prefix[50]; // Allocate enough memory for prefix
    sprintf(base_prefix, "+MQTTSUBRECV:%s,", subTopic);
    printf(base_prefix);
    // OLED_Init();
    // GPIO_Config();
    // CONNECT_TO_TCP("ASUS_2G","12345678900abDEF");

    CONNECT_TO_MQTT("ASUS_2G", "12345678900abDEF", subTopic);
    // Motor_Config();
    // OLED_ColorTurn(0);//0 normal display, 1 inverse color display
    // OLED_DisplayTurn(0);//0 normal display, 1 screen flip display
    while (1)
    {
#if Control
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

                // ����Ĭ��ָ��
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
#else
		if(wifi.buff_flag ==  1 && CONNECT_FLEG == 1)
		{
			wifi_rx_Control();
		}
#endif
    }
}
