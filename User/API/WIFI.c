#include <stdbool.h>

#include "delay.h"
#include "LED.h"
#include "wifi.h"
#include "common/iot_net.h"

static char mqtt_prefix[50]; // mqtt wifi模组固定at 内容

static u8* receive_data;
static u16 receive_data_cache_size; // 接受缓冲区大小
static uint16_t rec_data_len; // 去除前缀后数据长度
static iot_message_callback_t message_callback = NULL;

/**
 * 该wifi需要通过订阅的设备id对应topic 切分at指令
 * @param sub_topic
 */
void WIFI_INIT(char* sub_topic) {
    sprintf(mqtt_prefix, "+MQTTSUBRECV:%s,", sub_topic);
}

void WIFI_SEND(char* data) {
    USART1_SEND(data, strlen(data));
}


void WIFI_SEND_DATA(u8* data, u16 length) {
    USART1_SEND(data, length);
}

/**
 * 功能：检测WIFI的应答
 * 参数：
 *			 src：WIFI接收到数据的缓存区
 *       dest：要检测的应答信号
 *       timeout: 等待应答信号的查询超时时间
 * 返回值：
        1 代表指令成功
		0 代表响应超时
 *
 */
static char* destCheck;
static char* check = NULL;


uint8_t WIFI_CheckAck(char* src, char* dest, int timeout) {
    destCheck = dest;
    check = NULL;
    WIFI_SEND(src);
    while (timeout--) {
        delay_ms(1); //延时1ms
        if (wifi.buff_flag == 1) {
            if (check != NULL) {
                return 1;
            }
        }
    }
    return 0; //超时
}

static UINT8 printCache[600];
static UINT8 needPrint = 0;
static UINT16 bufferSize = 0;

void printWIfiData() {
    if (needPrint == 1) {
        printf(printCache);
        printf("bufferSize=%d\r\n", bufferSize);
        memset(printCache, 0, 600);
        needPrint = 0;
    }
}

/**
 * 处理mqtt 消息
 * @param base_prefix
 * @return
 */
static bool manage_mqtt_base_msg() {
    if (wifi.buff_length < 5) {
        return false;
    }

    memcpy(printCache, wifi.BUFF, wifi.buff_length);
    bufferSize = wifi.buff_length;
    needPrint = 1;

    char* data_start = strstr((char*)wifi.BUFF, mqtt_prefix);
    if (data_start != NULL) {
        // Calculate base prefix length
        uint16_t base_len = strlen(mqtt_prefix);
        char *first_dot, *second_dot;
        // 查找第一个点
        first_dot = strchr(data_start + base_len, ',');
        if (first_dot != NULL) {
            // 从第一个点的下一个位置开始查找第二个点
            second_dot = strchr(first_dot + 1, ',');

            if (second_dot != NULL) {
                // Calculate total prefix length (including dynamic number)
                uint16_t prefix_len = second_dot - (char*)data_start + 1;
                rec_data_len = wifi.buff_length - (data_start - (char*)wifi.BUFF) - prefix_len;

                // Print prefix length and data length
                // printf("Prefix Length: %d, Data Length: %d\r\n", prefix_len, data_len);

                if (rec_data_len > 0) {
                    // Extract data to a new byte array
                    memcpy(receive_data, data_start + prefix_len, rec_data_len);
                    return true;
                }
            }
        }
    }
    return false;
}


void wifiCallback(u8* buff, u16 length) {
    if (wifi.buff_flag == 1) {
        if (check == NULL) {
            check = strstr((char*)wifi.BUFF, destCheck);
        }
        if (strstr((char*)wifi.BUFF, "ERROR=104") == NULL) {
            if (manage_mqtt_base_msg()) {
                if (message_callback) {
                    message_callback(receive_data, rec_data_len);
                }
            };
        }
    }
}

/**
 * 功能：连接至TCP网络进行通信
 * 参数：
 *		 id:WIFI名称
 *       password:WIFI密码
 * 返回值：
        1 代表指令成功
        0 代表响应超时
 *
 */
void CONNECT_TO_TCP(u8* id, u8* password) {
    u8 buf[50];
    WIFI_CheckAck("+++", (char*)id, 1000); //确保其退出透传
    printf("1");
    while (!WIFI_CheckAck("AT+RESTORE\r\n", "OK", 5000));
    printf("2");
    while (!WIFI_CheckAck("AT\r\n", "OK", 1000));
    printf("3\n");
    while (!WIFI_CheckAck("AT+CWMODE=0\r\n", "OK", 2000));
    printf("4\n");
    sprintf((char*)buf, "AT+CWJAP=%s,%s\r\n", id, password);
    printf("5\n");
    while (!WIFI_CheckAck((char*)buf, "+CWJAP:1,", 5000));
    printf("6\n");
    while (!WIFI_CheckAck("AT+CIPMODE=1\r\n", "OK", 1000) != 0);
    printf("7\n");
    while (!WIFI_CheckAck("AT+CIPSTART=TCP,192.168.50.35,8899\r\n", "+CIPSTART:1", 3000));
    printf("8\n");
    while (!WIFI_CheckAck("AT+CIPSEND\r\n", "OK", 1000));
    WIFI_SEND(":Connected\r\n");
}

void CONNECT_TO_UDP(u8* id, u8* password) {
    u8 buf[50];

    WIFI_CheckAck("+++", (char*)id, 1500); //确保其退出透传
    while (!WIFI_CheckAck("AT+RESTORE\r\n", "OK", 5000));
    while (!WIFI_CheckAck("AT\r\n", "OK", 1000));
    while (!WIFI_CheckAck("AT+CWMODE=0\r\n", "OK", 2000));
    sprintf((char*)buf, "AT+CWJAP=%s,%s\r\n", id, password);
    while (!WIFI_CheckAck((char*)buf, "+CWJAP:1,", 5000));
    while (!WIFI_CheckAck("AT+CIPMODE=1\r\n", "OK", 1000) != 0);
    while (!WIFI_CheckAck("AT+CIPSTART=UDP,192.168.0.146,2345,1112,0\r\n", "+CIPSTART:1", 3000));
    //192.168.0.150,2345为IP地址 2345 端口号1112 是模块设置的端口号 0 UDP固定目标模式
    while (!WIFI_CheckAck("AT+CIPSEND\r\n", "OK", 1000));
    WIFI_SEND(":Connected\r\n");
}


void CONNECT_TO_MQTT(u8* wifiName, u8* password, u8* subTopic, u8* mqttHost, INT32 mqttPort,u8* mqttUserName,u8* mqttPassword) {
    u8 buf[50];
    printf("Starting MQTT connection setup...\n");
    while (!WIFI_CheckAck("AT+MQTTCLEAN\r\n", "OK", 1000)) {
        printf("Cleaning MQTT configuration...\n");
    }
    printf("MQTT configuration cleaned\n");

    while (!WIFI_CheckAck("AT+RESTORE\r\n", "OK", 5000)) {
        printf("Restoring WiFi module...\n");
    }

    printf("WiFi module restored\n");

    while (!WIFI_CheckAck("AT\r\n", "OK", 1000)) {
        printf("Checking AT command...\n");
    }

    printf("AT command OK\n");

    while (!WIFI_CheckAck("AT+CWMODE=0\r\n", "OK", 2000)) {
        printf("Setting STA mode...\n");
    }

    printf("STA mode set\n");

    sprintf((char*)buf, "AT+CWJAP=%s,%s\r\n", wifiName, password);
    while (!WIFI_CheckAck((char*)buf, "+CWJAP:1,", 5000)) {
        printf("Connecting to WiFi...\n");
    }

    printf("WiFi connected\n");

    // while(!WIFI_CheckAck("AT+MQTTLONGCLIENTID=WF-TEST2\r\n","OK",1000))
    // 	printf("Setting MQTT client ID...\n");
    // printf("MQTT client ID set\n");

    sprintf((char*)buf, "AT+MQTTLONGUSERNAME=%s\r\n", mqttUserName);
    while (!WIFI_CheckAck(buf, "OK", 2000)) {
        printf("MQTT name set ...\n");
    }

    sprintf((char*)buf, "AT+MQTTLONGPASSWORD=%s\r\n", mqttPassword);
    while (!WIFI_CheckAck(buf, "OK", 2000)) {
        printf("MQTT password set ...\n");
    }


    sprintf((char*)buf, "AT+MQTTCONN=%s,%d,0\r\n", mqttHost, mqttPort);
    while (!WIFI_CheckAck(buf, "MQTTCONNECTED:", 2000)) {
        printf("Connecting to MQTT server...\n");
    }

    printf("MQTT server connected\n");
    sprintf((char*)buf, "AT+MQTTSUB=%s,1\r\n", subTopic);
    while (!WIFI_CheckAck((char*)buf, "OK", 2000)) {
        printf("Subscribing to topic %s\n", subTopic);
    }
    printf("Topic subscribed %s\n", subTopic);
    // sprintf((char*)buf, "AT+MQTTPUBRAW=%s,32,0,0\r\n", "update");
    // while (!WIFI_CheckAck((char*)buf, "OK", 2000))
    // {
    // 	printf("Setting publish topic...\n");
    // }
    printf("MQTT connection setup completed\n");
}

int MQTT_SEND_DATA(UINT8* topic, UINT8* data, uint16_t length) {
    // 调用具体的WIFI模块实现发送逻辑
    u8 buf[50];
    sprintf((char*)buf, "AT+MQTTPUBRAW=%s,32,0,0\r\n", topic);
    if (WIFI_CheckAck((char*)buf, "OK", 2000)) {
        WIFI_SEND_DATA(data, length);
        return 0;
    }
    return -1;
}


/**
 * @brief 向指定主题发送数据
 * @param topic 主题名称
 * @param data 数据
 * @param length 数据长度
 * @return 0成功，其他失败
 */
int iot_net_send(UINT8* topic, UINT8* data, uint16_t length) {
    // 5. 发送数据
    if (MQTT_SEND_DATA((UINT8*)topic, data, length) != 0) {
        printf("publish topic err\n");
        mqtt_error_count++;
        if (mqtt_error_count >= 3) {
            iot_net_connect_mqtt(WIFI_SSID, WIFI_PWD, SUB_DEVICE_TOPIC, MQTT_HOST,MQTT_PORT,MQTT_USERNAME,MQTT_PASSWORD);
            LED_MQTT_Control(1);
            mqtt_error_count = 0;
        }
    }
    return 0;
}

/**
 * 初始化接受缓冲区
 * @param receive_buffer
 * @param receive_buffer_size
 */
void iot_net_init(UINT8* receive_buffer, uint16_t receive_buffer_size) {
    receive_data = receive_buffer;
    receive_data_cache_size = receive_buffer_size;
}

/**
 * @brief 注册MQTT消息回调函数
 * @param callback 回调函数
 */
void iot_net_register_callback(iot_message_callback_t callback) {
    message_callback = callback;
}


/**
 * @brief 连接到MQTT服务器
 * @param ssid WiFi名称
 * @param password WiFi密码
 * @param broker_ip MQTT服务器IP
 * @param broker_port MQTT服务器端口
 * @return 0成功，其他失败
 */
int iot_net_connect_mqtt(UINT8* ssid, UINT8* password, UINT8* subTopic, UINT8* mqttHost, INT32 mqttPort,u8* mqttUserName,u8* mqttPassword) {
    // 调用具体的WIFI模块实现
    CONNECT_TO_MQTT(ssid, password, subTopic, mqttHost, mqttPort,mqttUserName,mqttPassword);
    return 0;
}
