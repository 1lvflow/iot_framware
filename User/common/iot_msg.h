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

// 小灯控制
#pragma pack (1)
struct Light{
    UINT8 red; // 红色灯
    UINT8 blue; // 黄色灯
    UINT8 green; // 绿色灯
};
#pragma pack()

#endif //IOTMSG_H
