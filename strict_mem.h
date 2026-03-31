/*
 * Copyright (c) 2026 MarchBeta2087
 *
 * SPDX-License-Identifier: MIT
 * 
 * strict_mem.h: Strict Endianness 内存 I/O 库。
 * 
 * strict_mem.h: Memory I/O library of Strict Endianness.
 * 
 */
#ifndef STRICT_MEM_H
#define STRICT_MEM_H

#include "strict_common.h"

typedef struct {
    uint8_t *data;
    size_t size;
    size_t pos;
    endianess machine_endian;
    endianess target_endian;
    int should_swap;
    strict_error_t last_error;
} StrictMemory;

static inline StrictMemory* sm_open(void *buf, size_t size, endianess target_e) {
    if (!buf) return NULL;
    StrictMemory *sm = (StrictMemory*)malloc(sizeof(StrictMemory));
    if (!sm) return NULL;
    sm->data = (uint8_t*)buf; 
    sm->size = size; 
    sm->pos = 0;
    sm->machine_endian = get_endianness(); 
    sm->target_endian = target_e;
    sm->should_swap = (sm->machine_endian != sm->target_endian);
    sm->last_error = STRICT_OK;
    return sm;
}

static inline void sm_close(StrictMemory *sm) { if (sm) free(sm); }

/* --- 核心读写宏 (直接传递类型名以兼容 IntelliSense) --- */
#define SM_WRITE_IMPL(name, type, swap_func, elem_size, cast_type) \
static inline size_t sm_write_##name(StrictMemory *sm, const type *src, size_t count) { \
    size_t needed = count * elem_size; \
    if (sm->pos + needed > sm->size) { sm->last_error = STRICT_ERR_OVERFLOW; return 0; } \
    if (!sm->should_swap) { \
        memcpy(sm->data + sm->pos, src, needed); \
    } else { \
        for(size_t i=0; i<count; i++) { \
            type v = (type)swap_func((cast_type)src[i]); \
            memcpy(sm->data + sm->pos + (i*elem_size), &v, elem_size); \
        } \
    } \
    sm->pos += needed; return count; \
}

#define SM_READ_IMPL(name, type, swap_func, elem_size, cast_type) \
static inline size_t sm_read_##name(StrictMemory *sm, type *dest, size_t count) { \
    size_t needed = count * elem_size; \
    if (sm->pos + needed > sm->size) { sm->last_error = STRICT_ERR_OVERFLOW; return 0; } \
    memcpy(dest, sm->data + sm->pos, needed); \
    if (sm->should_swap) { \
        for(size_t i=0; i<count; i++) dest[i] = (type)swap_func((cast_type)dest[i]); \
    } \
    sm->pos += needed; return count; \
}

/* 生成基础函数 (不要在后面写重复的手动定义了！) */
SM_WRITE_IMPL(u8,  uint8_t,  SWAP8,  1, uint8_t);
SM_READ_IMPL(u8,  uint8_t,  SWAP8,  1, uint8_t);
SM_WRITE_IMPL(u16, uint16_t, SWAP16, 2, uint16_t);
SM_READ_IMPL(u16, uint16_t, SWAP16, 2, uint16_t);
SM_WRITE_IMPL(u32, uint32_t, SWAP32, 4, uint32_t);
SM_READ_IMPL(u32, uint32_t, SWAP32, 4, uint32_t);
SM_WRITE_IMPL(u64, uint64_t, SWAP64, 8, uint64_t);
SM_READ_IMPL(u64, uint64_t, SWAP64, 8, uint64_t);

/* 有符号包装 */
static inline size_t sm_write_i8(StrictMemory *sm, const int8_t *b, size_t c) { return sm_write_u8(sm, (const uint8_t*)b, c); }
static inline size_t sm_read_i8(StrictMemory *sm, int8_t *b, size_t c) { return sm_read_u8(sm, (uint8_t*)b, c); }
static inline size_t sm_write_i16(StrictMemory *sm, const int16_t *b, size_t c) { return sm_write_u16(sm, (const uint16_t*)b, c); }
static inline size_t sm_read_i16(StrictMemory *sm, int16_t *b, size_t c) { return sm_read_u16(sm, (uint16_t*)b, c); }
static inline size_t sm_write_i32(StrictMemory *sm, const int32_t *b, size_t c) { return sm_write_u32(sm, (const uint32_t*)b, c); }
static inline size_t sm_read_i32(StrictMemory *sm, int32_t *b, size_t c) { return sm_read_u32(sm, (uint32_t*)b, c); }
static inline size_t sm_write_i64(StrictMemory *sm, const int64_t *b, size_t c) { return sm_write_u64(sm, (const uint64_t*)b, c); }
static inline size_t sm_read_i64(StrictMemory *sm, int64_t *b, size_t c) { return sm_read_u64(sm, (uint64_t*)b, c); }

/* 浮点包装 */
static inline size_t sm_write_f32(StrictMemory *sm, const float32 *b, size_t c) { return sm_write_u32(sm, (const uint32_t*)b, c); }
static inline size_t sm_read_f32(StrictMemory *sm, float32 *b, size_t c) { return sm_read_u32(sm, (uint32_t*)b, c); }
static inline size_t sm_write_f64(StrictMemory *sm, const float64 *b, size_t c) { return sm_write_u64(sm, (const uint64_t*)b, c); }
static inline size_t sm_read_f64(StrictMemory *sm, float64 *b, size_t c) { return sm_read_u64(sm, (uint64_t*)b, c); }

/* 工具函数 */
static inline int sm_seek(StrictMemory *sm, size_t pos) {
    if (pos > sm->size) { sm->last_error = STRICT_ERR_OVERFLOW; return -1; }
    sm->pos = pos; return 0;
}

static inline size_t sm_write_string(StrictMemory *sm, const char *str) {
    if (!str) return 0;
    uint32_t len = (uint32_t)strlen(str);
    if (sm_write_u32(sm, &len, 1) != 1) return 0;
    if (sm->pos + len > sm->size) { sm->last_error = STRICT_ERR_OVERFLOW; return 0; }
    memcpy(sm->data + sm->pos, str, len);
    sm->pos += len;
    return (size_t)len;
}

#endif