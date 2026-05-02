#include "iot_net.h"

#include <stdio.h>
#include <string.h>

#include "systemc.h"
#include "common/iot_msg.h"

void iot_protocol_send_data(UINT64 cmmmand, UINT8* payload, UINT16 length) {
    // 1. 清空数组
    memset(send_data, 0, sizeof(send_data));
    // 2. 复制cmdPre到数组
    uint16_t offset = 0;
    memcpy(send_data + offset, &cmmmand, 8);
    offset += 8;
    // 3. 将指令内容追加到数组后
    memcpy(send_data + offset, payload, length);
    offset += length;
    // 4. 追加\r\n
    send_data[offset++] = '\r';
    send_data[offset++] = '\n';
    printf("send topic=%s %d\n",PUB_DEVICE_TOPIC, offset);
    // 5. 发送数据
    iot_net_send((UINT8*)PUB_DEVICE_TOPIC, send_data, offset);
}
