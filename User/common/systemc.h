//
// Created by jin on 2023/7/14.
//

#ifndef TLV2_FIRMWARE_SYSTEMC_H
#define TLV2_FIRMWARE_SYSTEMC_H

#include <stdint.h>




//**************************自定义数据类型转换************************
typedef uint8_t UINT8;
typedef uint16_t UINT16;
typedef uint32_t UINT32;
typedef uint64_t UINT64;
typedef int8_t INT8;
typedef int8_t  INT8;
typedef int16_t INT16;
typedef int32_t INT32;
typedef int64_t INT64;
#define    TRUE        1
#define    FALSE       0
typedef void* HANDLE;
typedef uint8_t BOOL;

typedef struct {
    UINT8 param[2];
}LShort;

typedef struct {
    UINT8 param[4];
}LInt;

typedef struct {
    UINT8 param[8];
}LLong;

typedef LShort ULShort;
typedef LInt ULInt;
typedef LLong ULLong;

// 大端组装数据
#define COMBINE_INT8_TO_INT16(msb, lsb)    (int16_t)((int16_t)(msb) << 8 | (lsb))
#define COMBINE_UINT8_TO_UINT16(msb, lsb)    (uint16_t)((uint16_t)(msb) << 8 | (lsb))
#define COMBINE_INT8_TO_INT32(b24, b16, b8, b0)    (int32_t)((int32_t)(b24) << 24 | (int32_t)(b16) << 16 | (int32_t)(b8) << 8 | (b0))
#define COMBINE_INT8_TO_UINT32(b24, b16, b8, b0)    (uint32_t)((uint32_t)(b24) << 24 | (uint32_t)(b16) << 16 | (uint32_t)(b8) << 8 | (b0))


// 小端(强制转换)
// 注意：部分内核对于 UINT16/UINT32 强转需要强制对齐，建议使用MEMCOPY方法转换
#define LTYPE_TO_UINT16(shortBytes)     *(UINT16*)(&shortBytes)
#define UINT16_TO_ULSHORT(param)     *(ULShort *)(&param)
#define LTYPE_TO_UINT32(shortBytes)     *(UINT32*)(&shortBytes)
#define UINT32_TO_ULInt(param)     *(ULInt *)(&param)

// 非unsigned
#define LTYPE_TO_INT16(shortBytes)     *(INT16*)(&shortBytes)
#define INT16_TO_LSHORT(param)     *(LShort *)(&param)
#define LTYPE_TO_INT32(shortBytes)     *(INT32*)(&shortBytes)
#define UINT32_TO_LInt(param)     *(LInt *)(&param)

//(基于内存拷贝转换end)
//**************************自定义数据类型转换(基于内存拷贝转换)************************


#endif //TLV2_FIRMWARE_SYSTEMC_H


