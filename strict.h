/*
 * Copyright (c) 2026 MarchBeta2087
 *
 * SPDX-License-Identifier: MIT
 * 
 * strict.h: Strict Endianness 包装。
 * 
 * strict.h: Wrapping of Strict Endianness.
 * 
 */
#ifndef STRICT_H
#define STRICT_H

#include "strict_common.h"
#include "strict_file.h"
#include "strict_mem.h"

/* 统一错误信息获取 */
static const char* strict_get_error_msg(strict_error_t err) {
    switch (err) {
        case STRICT_OK:           return "Success";
        case STRICT_ERR_IO:       return "I/O error (Disk/System)";
        case STRICT_ERR_INVALID_ARG: return "Invalid argument";
        case STRICT_ERR_NOMEM:    return "Memory allocation failed";
        case STRICT_ERR_BUFFER_SMALL: return "Buffer too small";
        case STRICT_ERR_OVERFLOW: return "Memory overflow/Out of bounds";
        default:                  return "Unknown error";
    }
}

#endif