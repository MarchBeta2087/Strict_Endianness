/*
 * Copyright (c) 2026 MarchBeta2087
 *
 * SPDX-License-Identifier: MIT
 * 
 * test.cpp: Strict Endianness 测试程序 C++ 版。
 * 
 * test.cpp: Test program of Strict Endianness(C++ Edition).
 * 
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "strict.h"

void check_64byte(char* filename){
    FILE *f;
    char bytes[64];
    #ifdef _MSC_VER
        fopen_s(&f, filename, "rb");
        fread_s(bytes, 64, 1, 64, f);
    #else
        f = fopen(filename, "rb");
        fread(bytes, 1, 64, f);
    #endif
    
    printf("File Content:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            printf("%02X ",(uint8_t)bytes[(i << 3) + j]);
        }
        printf("\n");
    }

    printf("\n");
}

void output_error(StrictFile* sf){
    if(sf->last_error != STRICT_OK) {
        printf("Error: %s\n", strict_get_error_msg(sf->last_error));
    } else {
        printf("Success\n");
    }
}

void test_files_u8_l(void) {
    printf("=== uint8_t Little Endian ===\n\n");
    char filename[32] = "test_u8_l.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_LITTLE_ENDIAN);
    uint8_t bufw[64];
    for(int i = 0; i < 64; i++){
        bufw[i] = (uint8_t)i;
    }
    sf_write_u8(test_w, (const uint8_t *)bufw, 64);

    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            printf("%02X ",(uint8_t)bufw[(i << 3) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_LITTLE_ENDIAN);
    uint8_t bufr[64];
    sf_read_u8(test_r, bufr, 64);

    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            printf("%02X ",(uint8_t)bufr[(i << 3) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_u8_b(void) {
    printf("=== uint8_t Big Endian ===\n\n");
    char filename[32] = "test_u8_b.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_BIG_ENDIAN);
    uint8_t bufw[64];
    for(int i = 0; i < 64; i++){
        bufw[i] = (uint8_t)i;
    }
    sf_write_u8(test_w, (const uint8_t *)bufw, 64);

    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            printf("%02X ",(uint8_t)bufw[(i << 3) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_BIG_ENDIAN);
    uint8_t bufr[64];
    sf_read_u8(test_r, bufr, 64);

    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            printf("%02X ",(uint8_t)bufr[(i << 3) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_i8_l(void) {
    printf("=== int8_t Little Endian ===\n\n");
    char filename[32] = "test_i8_l.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_LITTLE_ENDIAN);
    int8_t bufw[64];
    for(int i = 0; i < 64; i++){
        bufw[i] = (int8_t)(i - 32);
    }
    sf_write_i8(test_w, (const int8_t *)bufw, 64);

    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            printf("%02X ",(uint8_t)bufw[(i << 3) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_LITTLE_ENDIAN);
    int8_t bufr[64];
    sf_read_i8(test_r, bufr, 64);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            printf("%02X ",(uint8_t)bufr[(i << 3) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_i8_b(void) {
    printf("=== int8_t Big Endian ===\n\n");
    char filename[32] = "test_i8_b.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_BIG_ENDIAN);
    int8_t bufw[64];
    for(int i = 0; i < 64; i++){
        bufw[i] = (int8_t)(i - 32);
    }
    sf_write_i8(test_w, (const int8_t *)bufw, 64);

    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            printf("%02X ",(uint8_t)bufw[(i << 3) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_BIG_ENDIAN);
    int8_t bufr[64];
    sf_read_i8(test_r, bufr, 64);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            printf("%02X ",(uint8_t)bufr[(i << 3) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_u16_l(void) {
    printf("=== uint16_t Little Endian ===\n\n");
    char filename[32] = "test_u16_l.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_LITTLE_ENDIAN);
    uint16_t bufw[32];
    for(int i = 0; i < 32; i++){
        bufw[i] = (uint16_t)i;
    }
    sf_write_u16(test_w, (const uint16_t *)bufw, 32);
    
    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 4; j++){
            printf("%04X ",(uint16_t)bufw[(i << 2) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_LITTLE_ENDIAN);
    uint16_t bufr[32];
    sf_read_u16(test_r, bufr, 32);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 4; j++){
            printf("%04X ",(uint16_t)bufr[(i << 2) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_u16_b(void) {
    printf("=== uint16_t Big Endian ===\n\n");
    char filename[32] = "test_u16_b.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_BIG_ENDIAN);
    uint16_t bufw[32];
    for(int i = 0; i < 32; i++){
        bufw[i] = (uint16_t)i;
    }
    sf_write_u16(test_w, (const uint16_t *)bufw, 32);

    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 4; j++){
            printf("%04X ",(uint16_t)bufw[(i << 2) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_BIG_ENDIAN);
    uint16_t bufr[32];
    sf_read_u16(test_r, bufr, 32);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 4; j++){
            printf("%04X ",(uint16_t)bufr[(i << 2) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_i16_l(void) {
    printf("=== int16_t Little Endian ===\n\n");
    char filename[32] = "test_i16_l.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_LITTLE_ENDIAN);
    int16_t bufw[32];
    for(int i = 0; i < 32; i++){
        bufw[i] = (int16_t)(i - 16);
    }
    sf_write_i16(test_w, (const int16_t *)bufw, 32);

    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 4; j++){
            printf("%04X ",(uint16_t)bufw[(i << 2) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_LITTLE_ENDIAN);
    int16_t bufr[32];
    sf_read_i16(test_r, bufr, 32);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 4; j++){
            printf("%04X ",(uint16_t)bufr[(i << 2) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_i16_b(void) {
    printf("=== int16_t Big Endian ===\n\n");
    char filename[32] = "test_i16_b.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_BIG_ENDIAN);
    int16_t bufw[32];
    for(int i = 0; i < 32; i++){
        bufw[i] = (int16_t)(i - 16);
    }
    sf_write_i16(test_w, (const int16_t *)bufw, 32);
    
    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 4; j++){
            printf("%04X ",(uint16_t)bufw[(i << 2) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_BIG_ENDIAN);
    int16_t bufr[32];
    sf_read_i16(test_r, bufr, 32);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 4; j++){
            printf("%04X ",(uint16_t)bufr[(i << 2) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_u32_l(void) {
    printf("=== uint32_t Little Endian ===\n\n");
    char filename[32] = "test_u32_l.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_LITTLE_ENDIAN);
    uint32_t bufw[16];
    for(int i = 0; i < 16; i++){
        bufw[i] = (uint32_t)i;
    }
    sf_write_u32(test_w, (const uint32_t *)bufw, 16);

    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 2; j++){
            printf("%08X ",(uint32_t)bufw[(i << 1) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_LITTLE_ENDIAN);
    uint32_t bufr[16];
    sf_read_u32(test_r, bufr, 16);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 2; j++){
            printf("%08X ",(uint32_t)bufr[(i << 1) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_u32_b(void) {
    printf("=== uint32_t Big Endian ===\n\n");
    char filename[32] = "test_u32_b.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_BIG_ENDIAN);
    uint32_t bufw[16];
    for(int i = 0; i < 16; i++){
        bufw[i] = (uint32_t)i;
    }
    sf_write_u32(test_w, (const uint32_t *)bufw, 16);

    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 2; j++){
            printf("%08X ",(uint32_t)bufw[(i << 1) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_BIG_ENDIAN);
    uint32_t bufr[16];
    sf_read_u32(test_r, bufr, 16);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 2; j++){
            printf("%08X ",(uint32_t)bufr[(i << 1) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_i32_l(void) {
    printf("=== int32_t Little Endian ===\n\n");
    char filename[32] = "test_i32_l.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_LITTLE_ENDIAN);
    int32_t bufw[16];
    for(int i = 0; i < 16; i++){
        bufw[i] = (int32_t)(i - 8);
    }
    sf_write_i32(test_w, (const int32_t *)bufw, 16);
    
    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 2; j++){
            printf("%08X ",(uint32_t)bufw[(i << 1) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_LITTLE_ENDIAN);
    int32_t bufr[16];
    sf_read_i32(test_r, bufr, 16);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 2; j++){
            printf("%08X ",(uint32_t)bufr[(i << 1) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_i32_b(void) {
    printf("=== int32_t Big Endian ===\n\n");
    char filename[32] = "test_i32_b.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_BIG_ENDIAN);
    int32_t bufw[16];
    for(int i = 0; i < 16; i++){
        bufw[i] = (int32_t)(i - 8);
    }
    sf_write_i32(test_w, (const int32_t *)bufw, 16);

    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 2; j++){
            printf("%08X ",(uint32_t)bufw[(i << 1) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_BIG_ENDIAN);
    int32_t bufr[16];
    sf_read_i32(test_r, bufr, 16);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 2; j++){
            printf("%08X ",(uint32_t)bufr[(i << 1) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_u64_l(void) {
    printf("=== uint64_t Little Endian ===\n\n");
    char filename[32] = "test_u64_l.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_LITTLE_ENDIAN);
    uint64_t bufw[8];
    for(int i = 0; i < 8; i++){
        bufw[i] = (uint64_t)i;
    }
    sf_write_u64(test_w, (const uint64_t *)bufw, 8);

    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 1; j++){
            printf("%016llX ",(uint64_t)bufw[(i << 0) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_LITTLE_ENDIAN);
    uint64_t bufr[8];
    sf_read_u64(test_r, bufr, 8);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 1; j++){
            printf("%016llX ",(uint64_t)bufr[(i << 0) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_u64_b(void) {
    printf("=== uint64_t Big Endian ===\n\n");
    char filename[32] = "test_u64_b.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_BIG_ENDIAN);
    uint64_t bufw[8];
    for(int i = 0; i < 8; i++){
        bufw[i] = (uint64_t)i;
    }
    sf_write_u64(test_w, (const uint64_t *)bufw, 8);

    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 1; j++){
            printf("%016llX ",(uint64_t)bufw[(i << 0) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_BIG_ENDIAN);
    uint64_t bufr[8];
    sf_read_u64(test_r, bufr, 8);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 1; j++){
            printf("%016llX ",(uint64_t)bufr[(i << 0) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_i64_l(void) {
    printf("=== int64_t Little Endian ===\n\n");
    char filename[32] = "test_i64_l.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_LITTLE_ENDIAN);
    int64_t bufw[8];
    for(int i = 0; i < 8; i++){
        bufw[i] = (int64_t)(i - 4);
    }
    sf_write_i64(test_w, (const int64_t *)bufw, 8);
    
    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 1; j++){
            printf("%016llX ",(uint64_t)bufw[(i << 0) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_LITTLE_ENDIAN);
    int64_t bufr[8];
    sf_read_i64(test_r, bufr, 8);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 1; j++){
            printf("%016llX ",(uint64_t)bufr[(i << 0) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_i64_b(void) {
    printf("=== int64_t Big Endian ===\n\n");
    char filename[32] = "test_i64_b.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_BIG_ENDIAN);
    int64_t bufw[8];
    for(int i = 0; i < 8; i++){
        bufw[i] = (int64_t)(i - 4);
    }
    sf_write_i64(test_w, (const int64_t *)bufw, 8);
    
    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 1; j++){
            printf("%016llX ",(uint64_t)bufw[(i << 0) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_BIG_ENDIAN);
    int64_t bufr[8];
    sf_read_i64(test_r, bufr, 8);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 1; j++){
            printf("%016llX ",(uint64_t)bufr[(i << 0) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_f32_l(void) {
    printf("=== float32 Little Endian ===\n\n");
    char filename[32] = "test_f32_l.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_LITTLE_ENDIAN);
    float32 bufw[16];
    for(int i = 0; i < 16; i++){
        bufw[i] = (float32)(i - 8);
    }
    sf_write_f32(test_w, (const float32 *)bufw, 16);
    
    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 2; j++){
            printf("%+2.6f ",(double)bufw[(i << 1) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_LITTLE_ENDIAN);
    float32 bufr[16];
    sf_read_f32(test_r, bufr, 16);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 2; j++){
            printf("%+2.6f ",(double)bufr[(i << 1) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_f32_b(void) {
    printf("=== float32 Big Endian ===\n\n");
    char filename[32] = "test_f32_b.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_BIG_ENDIAN);
    float32 bufw[16];
    for(int i = 0; i < 16; i++){
        bufw[i] = (float32)(i - 8);
    }
    sf_write_f32(test_w, (const float32 *)bufw, 16);
    
    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 2; j++){
            printf("%+2.6f ",(double)bufw[(i << 1) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_BIG_ENDIAN);
    float32 bufr[16];
    sf_read_f32(test_r, bufr, 16);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 2; j++){
            printf("%+2.6f ",(double)bufr[(i << 1) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_f64_l(void) {
    printf("=== float64 Little Endian ===\n\n");
    char filename[32] = "test_f64_l.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_LITTLE_ENDIAN);
    float64 bufw[8];
    for(int i = 0; i < 8; i++){
        bufw[i] = (float64)(i - 4);
    }
    sf_write_f64(test_w, (const float64 *)bufw, 8);
    
    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 1; j++){
            printf("%+2.6f ",(double)bufw[(i << 0) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_LITTLE_ENDIAN);
    float64 bufr[8];
    sf_read_f64(test_r, bufr, 8);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 1; j++){
            printf("%+2.6f ",(double)bufr[(i << 0) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

void test_files_f64_b(void) {
    printf("=== float64 Big Endian ===\n\n");
    char filename[32] = "test_f64_b.bin";

    StrictFile* test_w;
    test_w = sf_open(filename, "wb", STRICT_BIG_ENDIAN);
    float64 bufw[8];
    for(int i = 0; i < 8; i++){
        bufw[i] = (float64)(i - 4);
    }
    sf_write_f64(test_w, (const float64 *)bufw, 8);
    
    output_error(test_w);
    sf_close(test_w);

    printf("Written Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 1; j++){
            printf("%+2.6f ",(double)bufw[(i << 0) + j]);
        }
        printf("\n");
    }

    printf("\n");

    StrictFile* test_r;
    test_r = sf_open(filename, "rb", STRICT_BIG_ENDIAN);
    float64 bufr[8];
    sf_read_f64(test_r, bufr, 8);
    
    output_error(test_r);
    sf_close(test_r);

    printf("Gotten Data:\n");
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 1; j++){
            printf("%+2.6f ",(double)bufr[(i << 0) + j]);
        }
        printf("\n");
    }

    printf("\n");

    check_64byte(filename);
}

int main(){
    test_files_u8_l();
    test_files_u8_b();
    test_files_i8_l();
    test_files_i8_b();
    test_files_u16_l();
    test_files_u16_b();
    test_files_i16_l();
    test_files_i16_b();
    test_files_u32_l();
    test_files_u32_b();
    test_files_i32_l();
    test_files_i32_b();
    test_files_u64_l();
    test_files_u64_b();
    test_files_i64_l();
    test_files_i64_b();
    test_files_f32_l();
    test_files_f32_b();
    test_files_f64_l();
    test_files_f64_b();
    return 0;
}