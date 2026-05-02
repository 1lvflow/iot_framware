#ifndef iot_net_H
#define iot_net_H

#include <stdint.h>

#include "systemc.h"


// wifi 配置
#define WIFI_SSID "ASUS_2G"
#define WIFI_PWD "12345678900abDEF"

// mqtt 配置
#define MQTT_HOST "192.168.50.155"
#define MQTT_PORT 1883

#define MQTT_USERNAME "client_4"
#define MQTT_PASSWORD "uAdaS4bR6W"

// 设备订阅的前缀
#define SUB_TOPIC_PRE "serverMsg/4/"
// 设备id
#define DEVICE_ID 1000000023
// 设备上行topic的前缀
#define PUB_TOPIC_PRE "clientMsg/4/"

// 使用字符串化拼接
#define STRINGIFY(x) #x
#define EXPAND_STRINGIFY(x) STRINGIFY(x)

// 定义的需要接受，发送的完整topic
#define SUB_DEVICE_TOPIC SUB_TOPIC_PRE EXPAND_STRINGIFY(DEVICE_ID)
#define PUB_DEVICE_TOPIC PUB_TOPIC_PRE EXPAND_STRINGIFY(DEVICE_ID)
/**
 * 发送缓冲区域
 */
#define SEND_DATA_LENGTH 600
static UINT8 send_data[SEND_DATA_LENGTH];

// 协议层抽象接口
static int mqtt_error_count = 0; // Allocate enough memory for prefix

// =================================================需要外部实现的接口start===========================================
/**
 * 需要外部实现
 * @brief 初始化协议层
 * @param buffer 接收缓冲区
 * @param buffer_size 缓冲区大小
 */
void iot_net_init(UINT8* receive_buffer, uint16_t receive_buffer_size);

/**
 * 需要外部实现
 * @brief 连接到MQTT服务器
 * @param ssid WiFi名称
 * @param password WiFi密码
 * @param subTopic MQTT服务器 订阅消息topic
 * @param mqttHost MQTT服务器 Host:Port
 * @return 0成功，其他失败
 */
int iot_net_connect_mqtt(UINT8* ssid, UINT8* password, UINT8* subTopic, UINT8* mqttHost,INT32 mqttPort,UINT8* mqttUserName,UINT8* mqttPassword);

/**
 *需要外部实现
 * @brief 订阅指定主题
 * @param topic 主题名称
 * @param qos QoS级别
 * @return 0成功，其他失败
 */
int iot_net_subscribe_topic(UINT8* topic, UINT8 qos);

/**
 * @brief 向指定主题发送数据
 * @param topic 主题名称
 * @param data 数据
 * @param length 数据长度
 * @return 0成功，其他失败
 */
int iot_net_send(UINT8* topic, UINT8* data, uint16_t length);

/**
 * @brief 注册MQTT消息回调函数
 * @param callback 回调函数
 */
typedef void (*iot_message_callback_t)(UINT8* receive_data, UINT16 data_length);
void iot_net_register_callback(iot_message_callback_t callback);

// =================================================需要外部实现的接口end===========================================

// =================================================协议解析层需要处理的内容===========================================
/**
 * 发送指定信息，需要额外处理前缀
 * @param payload
 * @param length
 */
void iot_protocol_send_data(UINT64 cmmmand, UINT8* payload, UINT16 length);


#endif // iot_net_H
