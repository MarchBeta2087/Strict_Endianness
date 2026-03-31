/*
 * Copyright (c) 2026 MarchBeta2087
 *
 * SPDX-License-Identifier: MIT
 * 
 * fixed_float.h: 统一的 float32 和 float64 类型。
 * 
 * fixed_float.h: Unified types of float32 and float64.
 * 
 */
#ifndef FIXED_FLOAT_H
#define FIXED_FLOAT_H

#include <float.h>
#include <stdint.h>

/* --- 1. 探测 C++23 的 <stdfloat> (最现代的方式) --- */
#if defined(__cplusplus) && (__cplusplus >= 202100L) && defined(__has_include)
    #if __has_include(<stdfloat>)
        #include <stdfloat>
        #if defined(__STDCPP_FLOAT32_T__)
            typedef std::float32_t float32;
            #define HAS_FLOAT32
        #endif
        #if defined(__STDCPP_FLOAT64_T__)
            typedef std::float64_t float64;
            #define HAS_FLOAT64
        #endif
    #endif
#endif

/* --- 2. 探测 C23 或 GCC/Clang 的扩展类型 _FloatN --- */
#ifndef HAS_FLOAT32
    /* GCC 7+, Clang 15+, 或者符合 C23 标准 */
    #if (defined(__STDC_VERSION__) && __STDC_VERSION__ > 201710L) || \
        (defined(__GNUC__) && !defined(__STRICT_ANSI__)) || \
        (defined(__clang__))
        
        /* 仅在编译器明确支持时使用 */
        #if defined(__FLT32_MANT_DIG__)
            typedef _Float32 float32;
            #define HAS_FLOAT32
        #endif
    #endif
#endif

#ifndef HAS_FLOAT64
    #if (defined(__STDC_VERSION__) && __STDC_VERSION__ > 201710L) || \
        (defined(__GNUC__) && !defined(__STRICT_ANSI__)) || \
        (defined(__clang__))
        
        #if defined(__FLT64_MANT_DIG__)
            typedef _Float64 float64;
            #define HAS_FLOAT64
        #endif
    #endif
#endif

/* --- 3. 兜底方案：映射到标准 float/double (最通用的方式) --- */
/* 绝大多数系统上，float=32bit, double=64bit */

#ifndef HAS_FLOAT32
    /* 校验 float 是否符合 IEEE 754 单精度要求 (24位尾数) */
    #if FLT_MANT_DIG == 24
        typedef float float32;
        #define HAS_FLOAT32
    #else
        #error "System does not support a standard 32-bit float!"
    #endif
#endif

#ifndef HAS_FLOAT64
    /* 校验 double 是否符合 IEEE 754 双精度要求 (53位尾数) */
    #if DBL_MANT_DIG == 53
        typedef double float64;
        #define HAS_FLOAT64
    #else
        #error "System does not support a standard 64-bit float!"
    #endif
#endif

/* --- 4. 静态断言校验 (确保万无一失) --- */
/* 仅在 C11/C++11 及以上版本进行大小检查 */
#if defined(__cplusplus) && __cplusplus >= 201103L
    static_assert(sizeof(float32) == 4, "float32 size mismatch");
    static_assert(sizeof(float64) == 8, "float64 size mismatch");
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
    _Static_assert(sizeof(float32) == 4, "float32 size mismatch");
    _Static_assert(sizeof(float64) == 8, "float64 size mismatch");
#endif

#endif /* FIXED_FLOAT_H */