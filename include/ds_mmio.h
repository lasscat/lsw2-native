/*
 * lsw2-native: Nintendo DS Hardware MMIO Bridge & Math Coprocessor Helpers.
 *
 * Replaces all direct `*(vu32 *)0x0400xxxx` dereferences with portable C11
 * handlers backed by the native hardware state (DIV, SQRT, GX, PPU, DMA, IRQ).
 */
#ifndef LSW2_DS_MMIO_H
#define LSW2_DS_MMIO_H

#include "ds_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Common ARM9 MMIO register addresses (0x0400xxxx). */
enum {
    DS_REG_DISPCNT       = 0x04000000u,
    DS_REG_DISPSTAT      = 0x04000004u,
    DS_REG_VCOUNT        = 0x04000006u,
    DS_REG_DISPCAPCNT    = 0x04000064u,
    DS_REG_DISPCNT_SUB   = 0x04001000u,
    DS_REG_KEYINPUT      = 0x04000130u,
    DS_REG_IME           = 0x04000208u,
    DS_REG_IE            = 0x04000210u,
    DS_REG_IF            = 0x04000214u,
    DS_REG_VRAMCNT_A     = 0x04000240u,
    DS_REG_DIVCNT        = 0x04000280u,
    DS_REG_DIV_NUMER     = 0x04000290u,
    DS_REG_DIV_DENOM     = 0x04000298u,
    DS_REG_DIV_RESULT    = 0x040002A0u,
    DS_REG_DIVREM_RESULT = 0x040002A8u,
    DS_REG_SQRTCNT       = 0x040002B0u,
    DS_REG_SQRT_RESULT   = 0x040002B4u,
    DS_REG_SQRT_PARAM    = 0x040002B8u,
    DS_REG_POSTFLG       = 0x04000300u,
    DS_REG_POWCNT1       = 0x04000304u,
    DS_REG_GXFIFO        = 0x04000400u,
    DS_REG_MTX_MODE      = 0x04000440u,
    DS_REG_MTX_PUSH      = 0x04000444u,
    DS_REG_MTX_POP       = 0x04000448u,
    DS_REG_MTX_STORE     = 0x0400044Cu,
    DS_REG_MTX_RESTORE   = 0x04000450u,
    DS_REG_MTX_IDENTITY  = 0x04000454u,
    DS_REG_GXSTAT        = 0x04000600u
};

/* Reset MMIO state (for runtime init and unit tests). */
void ds_mmio_reset(void);

/* Optional MMIO write observer (for FIFO/MMIO unit tests and M4 hardware sinks). */
typedef void (*ds_mmio_write_observer_fn)(u32 addr, u32 width, u32 val);
void ds_mmio_set_write_observer(ds_mmio_write_observer_fn fn);

/* Portable MMIO read/write handlers. */
u8   ds_mmio_r8(u32 addr);
u16  ds_mmio_r16(u32 addr);
u32  ds_mmio_r32(u32 addr);
u64  ds_mmio_r64(u32 addr);
void ds_mmio_w8(u32 addr, u8 val);
void ds_mmio_w16(u32 addr, u16 val);
void ds_mmio_w32(u32 addr, u32 val);
void ds_mmio_w64(u32 addr, u64 val);

#define DS_MMIO_R8(addr)     ds_mmio_r8((u32)(addr))
#define DS_MMIO_R16(addr)    ds_mmio_r16((u32)(addr))
#define DS_MMIO_R32(addr)    ds_mmio_r32((u32)(addr))
#define DS_MMIO_R64(addr)    ds_mmio_r64((u32)(addr))
#define DS_MMIO_W8(addr, v)  ds_mmio_w8((u32)(addr), (u8)(v))
#define DS_MMIO_W16(addr, v) ds_mmio_w16((u32)(addr), (u16)(v))
#define DS_MMIO_W32(addr, v) ds_mmio_w32((u32)(addr), (u32)(v))
#define DS_MMIO_W64(addr, v) ds_mmio_w64((u32)(addr), (u64)(v))

/*
 * Bit-exact Nintendo DS hardware DIV / SQRT helpers.
 * Matches NDS ARM9 coprocessor semantics (including divide-by-zero returning
 * num < 0 ? 1 : -1 and INT64_MIN / -1 == INT64_MIN).
 */
s32 ds_hw_div32(s32 num, s32 den);
s32 ds_hw_rem32(s32 num, s32 den);
s64 ds_hw_div64(s64 num, s64 den);
s64 ds_hw_rem64(s64 num, s64 den);
u32 ds_hw_sqrt32(u32 x);
u32 ds_hw_sqrt64(u64 x);

#ifdef __cplusplus
}
#endif

#endif /* LSW2_DS_MMIO_H */
