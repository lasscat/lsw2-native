/*
 * lsw2-native: Exact-width ARM32 / NDS EABI scalar & address types.
 *
 * Immutable ABI contract (Milestone M1). Never use host `long` for 32-bit
 * values (LP64 macOS/Linux makes `long` 64-bit). All pointers stored inside
 * DS memory or passed across DS game functions use `ds_ptr` (uint32_t).
 */
#ifndef LSW2_DS_TYPES_H
#define LSW2_DS_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef int8_t   s8;
typedef uint8_t  u8;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int32_t  s32;
typedef uint32_t u32;
typedef int64_t  s64;
typedef uint64_t u64;
typedef float    f32;
typedef double   f64;

typedef volatile int8_t   vs8;
typedef volatile uint8_t  vu8;
typedef volatile int16_t  vs16;
typedef volatile uint16_t vu16;
typedef volatile int32_t  vs32;
typedef volatile uint32_t vu32;
typedef volatile int64_t  vs64;
typedef volatile uint64_t vu64;

/* Fixed-point aliases used by NitroSDK / game math (Q19.12 / Q3.12). */
typedef s32 fx32;
typedef s16 fx16;
typedef s64 fx64;
typedef s64 fx64c;

/* 32-bit Nintendo DS virtual address (ITCM, Main RAM, DTCM, VRAM, Scratch). */
typedef uint32_t ds_ptr;

/* 3D fixed-point vector passed by value in a few game functions (12 bytes). */
typedef struct ds_vec3 {
    s32 x;
    s32 y;
    s32 z;
} ds_vec3;

#ifndef DS_UNUSED
#define DS_UNUSED(x) ((void)(x))
#endif

#ifdef __cplusplus
#define DS_STATIC_ASSERT(cond, msg) static_assert((cond), msg)
#else
#define DS_STATIC_ASSERT(cond, msg) _Static_assert((cond), msg)
#endif

DS_STATIC_ASSERT(sizeof(s8) == 1 && sizeof(u8) == 1, "s8/u8 must be 1 byte");
DS_STATIC_ASSERT(sizeof(s16) == 2 && sizeof(u16) == 2, "s16/u16 must be 2 bytes");
DS_STATIC_ASSERT(sizeof(s32) == 4 && sizeof(u32) == 4, "s32/u32 must be 4 bytes");
DS_STATIC_ASSERT(sizeof(s64) == 8 && sizeof(u64) == 8, "s64/u64 must be 8 bytes");
DS_STATIC_ASSERT(sizeof(ds_ptr) == 4, "ds_ptr must be 4 bytes");
DS_STATIC_ASSERT(sizeof(ds_vec3) == 12, "ds_vec3 must be 12 bytes");

#endif /* LSW2_DS_TYPES_H */
