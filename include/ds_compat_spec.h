/*
 * lsw2-native C11/C++17 Compatibility & 32-bit NDS Virtual Arena Specification.
 *
 * Milestone M1 will split/implement this contract into:
 *   include/ds_types.h
 *   include/ds_mem.h
 *   include/ds_mmio.h
 *   include/ds_vcall.h
 *   include/ds_compat.h   (umbrella header included by all src/game/func_*.c)
 *
 * Kept intentionally self-contained so workers in M3 have an exact, immutable ABI.
 */
#ifndef LSW2_DS_COMPAT_SPEC_H
#define LSW2_DS_COMPAT_SPEC_H

#include <stdint.h>
#include <stddef.h>

/* Exact-width types matching ARM32 EABI / mwccarm (NOT host LP64 `long`!) */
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

/* 32-bit Nintendo DS virtual address (ITCM 0x01ff8000, Main RAM 0x02000000, DTCM 0x027e0000) */
typedef uint32_t ds_ptr;

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Contiguous or mapped NDS memory arena.
 * M1 defines the exact address-translation inline helper `ds_va_to_host(ds_ptr va)`
 * and `ds_host_to_va(const void *p)` (supporting Main RAM, ITCM, DTCM, and VRAM).
 */
extern uint8_t *g_ds_main_ram; /* 4 MiB at 0x02000000..0x023fffff */
extern uint8_t *g_ds_itcm;     /* 32 KiB at 0x01ff8000..0x01ffffff */
extern uint8_t *g_ds_dtcm;     /* 16 KiB at 0x027e0000..0x027e3fff */

void *ds_va_to_host(ds_ptr va);
ds_ptr ds_host_to_va(const void *ptr);

/* Typed host pointer from 32-bit DS virtual address */
#define DS_PTR(T, va) ((T *)ds_va_to_host((ds_ptr)(va)))

/* Byte-offset access replacing M2C_FIELD(base, T*, offset) */
#define DS_FIELD_PTR(T, base_va, off) ((T *)ds_va_to_host((ds_ptr)((ds_ptr)(base_va) + (u32)(off))))
#define DS_FIELD_R(T, base_va, off)   (*DS_FIELD_PTR(T, (base_va), (off)))
#define DS_FIELD_W(T, base_va, off, v) (*DS_FIELD_PTR(T, (base_va), (off)) = (v))

/* Symbol address lookup (for data_XXXXXXXX / func_XXXXXXXX mapped in the NDS arena/table) */
#define DS_ADDR(sym) ds_sym_addr_##sym

/* Hardware MMIO bridge (0x0400xxxx -> native C hardware/runtime handlers) */
u8  ds_mmio_r8(u32 addr);
u16 ds_mmio_r16(u32 addr);
u32 ds_mmio_r32(u32 addr);
void ds_mmio_w8(u32 addr, u8 val);
void ds_mmio_w16(u32 addr, u16 val);
void ds_mmio_w32(u32 addr, u32 val);

#define DS_MMIO_R8(addr)     ds_mmio_r8((u32)(addr))
#define DS_MMIO_R16(addr)    ds_mmio_r16((u32)(addr))
#define DS_MMIO_R32(addr)    ds_mmio_r32((u32)(addr))
#define DS_MMIO_W8(addr, v)  ds_mmio_w8((u32)(addr), (u8)(v))
#define DS_MMIO_W16(addr, v) ds_mmio_w16((u32)(addr), (u16)(v))
#define DS_MMIO_W32(addr, v) ds_mmio_w32((u32)(addr), (u32)(v))

/* Hardware DIV / SQRT convenience helpers (replacing 0x04000280..0x040002b8 MMIO sequences) */
s32 ds_hw_div32(s32 num, s32 den);
s64 ds_hw_div64(s64 num, s32 den);
u32 ds_hw_sqrt32(u32 x);
u32 ds_hw_sqrt64(u64 x);

/* Native dispatch table: resolves 32-bit NDS function address -> host function pointer */
void *ds_lookup_fn(ds_ptr fn_va);

/* Virtual call through vptr at +0 of a DS object */
#define DS_VCALL(obj_va, slot_byte_off, FN_TYPE, ...)                     \
    (((FN_TYPE)ds_lookup_fn(                                              \
        DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, (obj_va), 0), (slot_byte_off)) \
    ))(__VA_ARGS__))

#ifdef __cplusplus
}
#endif

#endif /* LSW2_DS_COMPAT_SPEC_H */
