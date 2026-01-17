//
// Created by jy on 2026/1/2.
//

#ifndef IOTMSG_H
#define IOTMSG_H
#include "systemc.h"


// 协议定义的数据
struct NetPacket {
    UINT64 command; // 指令类型
    UINT8* payload; // 指令数据
};

struct ClientCmdPre {
    UINT64 deviceId; // 设备id
    UINT64 command; // 指令类型
};

struct Hygrothermograph {
    float temp; // 恩度
    float humidity; // 湿度
    double light; // 湿度
};


#pragma pack (1)
// 定义消息结构体
struct CarControl {
    UINT8 wheel1; // 第一个轮子状态
    UINT8 wheel2; //
    UINT8 wheel3; //
    UINT8 wheel4; //
};


#pragma pack()
#endif //IOTMSG_H
