/*
 * Copyright (c) 2026 MarchBeta2087
 *
 * SPDX-License-Identifier: MIT
 * 
 * strict_file.h: Strict Endianness 文件 I/O 库。
 * 
 * strict_file.h: File I/O library of Strict Endianness.
 * 
 */
#ifndef STRICT_FILE_H
#define STRICT_FILE_H

#include <stdio.h>
#include "strict_common.h"

typedef struct {
    FILE *fp;
    endianess machine_endian;
    endianess file_endian;
    int should_swap;
    strict_error_t last_error;
    char *internal_buf; 
} StrictFile;

/* 管理函数 */
static inline StrictFile* sf_open(const char* path, const char* mode, endianess file_e) {
    FILE *f;
    #ifdef _MSC_VER
    fopen_s(&f, path, mode);
    #else
    f = fopen(path, mode);
    #endif

    if (!f) return NULL;
    StrictFile *sf = (StrictFile*)malloc(sizeof(StrictFile));
    sf->fp = f;
    sf->last_error = STRICT_OK;
    sf->internal_buf = NULL;
    sf->machine_endian = get_endianness();
    sf->file_endian = file_e;
    sf->should_swap = (sf->machine_endian != sf->file_endian && file_e != STRICT_UNKNOWN_ENDIAN);
    return sf;
}

static inline void sf_set_buffer(StrictFile *sf, size_t buf_size) {
    if (!sf || !sf->fp || buf_size == 0) return;
    if (sf->internal_buf) free(sf->internal_buf);
    sf->internal_buf = (char*)malloc(buf_size);
    if (sf->internal_buf) setvbuf(sf->fp, sf->internal_buf, _IOFBF, buf_size);
    else sf->last_error = STRICT_ERR_NOMEM;
}

static inline void sf_close(StrictFile *sf) {
    if (sf) { if (sf->fp) fclose(sf->fp); if (sf->internal_buf) free(sf->internal_buf); free(sf); }
}

/* 辅助原始读 */
static inline size_t _sf_raw_read(StrictFile *sf, void *dest, size_t d_size, size_t count, size_t e_size) {
    if (!sf || !sf->fp) return 0;
#ifdef _MSC_VER
    size_t read_count = fread_s(dest, d_size, e_size, count, sf->fp);
    if (read_count < count) { // 修改这里：读取数小于请求数才可能出错
        if (ferror(sf->fp)) sf->last_error = STRICT_ERR_IO;
    }
    return read_count;
#else
    size_t res = fread(dest, e_size, count, sf->fp);
    if (res < count && ferror(sf->fp)) sf->last_error = STRICT_ERR_IO;
    return res;
#endif
}

#define SF_WRITE_IMPL(name, type, swap_func, size, uint_t) \
static inline size_t sf_write_##name(StrictFile *sf, const type *buf, size_t count) { \
    if (!sf->should_swap) return fwrite(buf, size, count, sf->fp); \
    size_t total = 0; type temp[16]; \
    for (size_t i = 0; i < count; i += 16) { \
        size_t b = (count - i < 16) ? (count - i) : 16; \
        for (size_t j = 0; j < b; j++) temp[j] = (type)swap_func((uint_t)buf[i+j]); \
        total += fwrite(temp, size, b, sf->fp); \
    } return total; \
}

#define SF_READ_IMPL(name, type, swap_func, size, uint_t) \
static inline size_t sf_read_##name(StrictFile *sf, type *buf, size_t count) { \
    size_t res = _sf_raw_read(sf, buf, count * size, count, size); \
    if (sf->should_swap && res > 0) { \
        for (size_t i = 0; i < res; i++) buf[i] = (type)swap_func((uint_t)buf[i]); \
    } return res; \
}

SF_WRITE_IMPL(u8,  uint8_t,  SWAP8,  1, uint8_t)
SF_READ_IMPL(u8,  uint8_t,  SWAP8,  1, uint8_t)
SF_WRITE_IMPL(u16, uint16_t, SWAP16, 2, uint16_t)
SF_READ_IMPL(u16, uint16_t, SWAP16, 2, uint16_t)
SF_WRITE_IMPL(u32, uint32_t, SWAP32, 4, uint32_t)
SF_READ_IMPL(u32, uint32_t, SWAP32, 4, uint32_t)
SF_WRITE_IMPL(u64, uint64_t, SWAP64, 8, uint64_t)
SF_READ_IMPL(u64, uint64_t, SWAP64, 8, uint64_t)

/* 有符号转换 */
static inline size_t sf_write_i8(StrictFile *sf, const int8_t *b, size_t c) { return fwrite(b, 1, c, sf->fp); }
static inline size_t sf_read_i8(StrictFile *sf, int8_t *b, size_t c) { return _sf_raw_read(sf, b, c, c, 1); }
static inline size_t sf_write_i16(StrictFile *sf, const int16_t *b, size_t c) { return sf_write_u16(sf, (const uint16_t*)b, c); }
static inline size_t sf_read_i16(StrictFile *sf, int16_t *b, size_t c) { return sf_read_u16(sf, (uint16_t*)b, c); }
static inline size_t sf_write_i32(StrictFile *sf, const int32_t *b, size_t c) { return sf_write_u32(sf, (const uint32_t*)b, c); }
static inline size_t sf_read_i32(StrictFile *sf, int32_t *b, size_t c) { return sf_read_u32(sf, (uint32_t*)b, c); }
static inline size_t sf_write_i64(StrictFile *sf, const int64_t *b, size_t c) { return sf_write_u64(sf, (const uint64_t*)b, c); }
static inline size_t sf_read_i64(StrictFile *sf, int64_t *b, size_t c) { return sf_read_u64(sf, (uint64_t*)b, c); }

/* 浮点数 */
static inline size_t sf_write_f32(StrictFile *sf, const float32 *b, size_t c) { return sf_write_u32(sf, (const uint32_t*)b, c); }
static inline size_t sf_read_f32(StrictFile *sf, float32 *b, size_t c) { return sf_read_u32(sf, (uint32_t*)b, c); }
static inline size_t sf_write_f64(StrictFile *sf, const float64 *b, size_t c) { return sf_write_u64(sf, (const uint64_t*)b, c); }
static inline size_t sf_read_f64(StrictFile *sf, float64 *b, size_t c) { return sf_read_u64(sf, (uint64_t*)b, c); }

/* 高级功能 */
static inline int sf_seek(StrictFile *sf, strict_off_t off, int whence) { 
    if (STRICT_FSEEK(sf->fp, off, whence) != 0) { sf->last_error = STRICT_ERR_IO; return -1; } return 0; 
}
static inline strict_off_t sf_tell(StrictFile *sf) { 
    strict_off_t p = STRICT_FTELL(sf->fp); if (p == -1) sf->last_error = STRICT_ERR_IO; return p; 
}
static inline size_t sf_align(StrictFile *sf, size_t align) {
    if (!sf || !sf->fp || align <= 1) return 0;
    strict_off_t cur = sf_tell(sf);
    if (cur == -1) return 0;
    size_t rem = (size_t)(cur % align);
    if (rem == 0) return 0;
    size_t pad = align - rem;
    size_t written = 0;
    for (size_t i = 0; i < pad; i++) {
        if (fputc(0, sf->fp) != EOF) written++;
    }
    return written;
}
static inline size_t sf_write_string(StrictFile *sf, const char *str) {
    uint32_t len = (uint32_t)strlen(str); sf_write_u32(sf, &len, 1); return fwrite(str, 1, len, sf->fp);
}
static inline char* sf_read_string(StrictFile *sf) {
    uint32_t len = 0; if (sf_read_u32(sf, &len, 1) != 1) return NULL;
    char *s = (char*)malloc(len + 1); if (!s) return NULL;
    if (_sf_raw_read(sf, s, len, len, 1) != len) { free(s); return NULL; }
    s[len] = '\0'; return s;
}

static inline void strict_flush(StrictFile *sf) {
    if (sf && sf->fp) {
        if (fflush(sf->fp) != 0) { sf->last_error = STRICT_ERR_IO; } /* 修正分号位置 */
    }
}

#endif