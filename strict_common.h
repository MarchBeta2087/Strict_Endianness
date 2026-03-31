/*
 * Copyright (c) 2026 MarchBeta2087
 *
 * SPDX-License-Identifier: MIT
 * 
 * strict_common.h: Strict Endianness 核心定义。
 * 
 * strict_common.h: Core Definitions of Strict Endianness.
 * 
 */
#ifndef STRICT_COMMON_H
#define STRICT_COMMON_H

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "fixed_float.h"

/* 端序定义：使用前缀防止宏冲突 */
typedef enum {
    STRICT_LITTLE_ENDIAN,
    STRICT_BIG_ENDIAN,
    STRICT_UNKNOWN_ENDIAN
} endianess;

typedef enum {
    STRICT_OK = 0,
    STRICT_ERR_IO,
    STRICT_ERR_INVALID_ARG,
    STRICT_ERR_NOMEM,
    STRICT_ERR_BUFFER_SMALL,
    STRICT_ERR_OVERFLOW
} strict_error_t;

/* 字节交换内置函数 */
static inline uint8_t SWAP8(uint8_t x) { return x; }

#if defined(_MSC_VER)
    #include <stdlib.h>
    #define SWAP16 _byteswap_ushort
    #define SWAP32 _byteswap_ulong
    #define SWAP64 _byteswap_uint64
#elif defined(__GNUC__) || defined(__clang__)
    #define SWAP16 __builtin_bswap16
    #define SWAP32 __builtin_bswap32
    #define SWAP64 __builtin_bswap64
#else
    static inline uint16_t SWAP16(uint16_t x) { return (x << 8) | (x >> 8); }
    static inline uint32_t SWAP32(uint32_t x) {
        return ((x << 24) | ((x << 8) & 0xff0000) | ((x >> 8) & 0xff00) | (x >> 24));
    }
    static inline uint64_t SWAP64(uint64_t x) {
        x = (x & 0x00000000FFFFFFFF) << 32 | (x & 0xFFFFFFFF00000000) >> 32;
        x = (x & 0x0000FFFF0000FFFF) << 16 | (x & 0xFFFF0000FFFF0000) >> 16;
        x = (x & 0x00FF00FF00FF00FF) << 8  | (x & 0xFF00FF00FF00FF00) >> 8;
        return x;
    }
#endif

static inline endianess get_endianness() {
    uint32_t u32 = 0x01020304;
    uint8_t bytes[4];
    memcpy(bytes, &u32, 4);
    if (bytes[0] == 0x04) return STRICT_LITTLE_ENDIAN;
    if (bytes[0] == 0x01) return STRICT_BIG_ENDIAN;
    return STRICT_UNKNOWN_ENDIAN;
}

/* 64位文件偏移支持 */
#if defined(_MSC_VER)
    typedef __int64 strict_off_t;
    #define STRICT_FSEEK _fseeki64
    #define STRICT_FTELL _ftelli64
#else
    #define _FILE_OFFSET_BITS 64
    #include <sys/types.h>
    typedef off_t strict_off_t;
    #define STRICT_FSEEK fseeko
    #define STRICT_FTELL ftello
#endif

#endif