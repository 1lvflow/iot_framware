#include "iot_net.h"

#include <stdio.h>
#include <string.h>

#include "systemc.h"
#include "common/iot_msg.h"

void iot_protocol_send_data(UINT64 deviceId, UINT64 cmmmand, UINT8* payload, UINT16 length) {
    struct ClientCmdPre cmdPre;
    cmdPre.deviceId = deviceId;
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
    iot_net_send((UINT8*)pubTopic, send_data, offset);
}
