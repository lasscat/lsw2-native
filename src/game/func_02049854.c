/* Converted from lsw2-cpp (func_02049854) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    DIV_MODE_64_64 = 2,
    SQRT_MODE_64   = 1,
    MATH_BUSY      = 0x8000,
    FX_SHIFT       = 12,
    FX_HALF        = 0x800
};

/* Byte offsets from the DS addresses used by the frozen ARM window. */
enum {
    OFF_SELF_OTHER   = 0x04,
    OFF_SELF_GROUP   = 0x34,
    OFF_GROUP_OWNER  = 0x00,
    OFF_GROUP_ENTRIES = 0x08,
    OFF_GROUP_COUNT  = 0x68,
    ENTRY_SIZE       = 12,
    OFF_BODY_A       = 0x1bc,
    OFF_BODY_B       = 0x1c8,
    OFF_ACTOR_STATE  = 0x0c,
    OFF_ACTOR_VEL    = 0x6c,
    OFF_ACTOR_KIND   = 0x6bb
};

/* Squared distance from a to b using the 64-bit sqrt coprocessor.
   MMIO registers, widths and write/poll/read order match the ARM exactly. */
static s32 vec_dist(ds_ptr a, ds_ptr b) {
    s32 x = DS_FIELD_R(s32, b, 0) - DS_FIELD_R(s32, a, 0);
    s32 y = DS_FIELD_R(s32, b, 4) - DS_FIELD_R(s32, a, 4);
    s32 z = DS_FIELD_R(s32, b, 8) - DS_FIELD_R(s32, a, 8);
    s64 t = (s64) x * x + (s64) y * y + (s64) z * z;
    u64 p = (u64) t << 2;
    DS_MMIO_W16(DS_REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) p);
    DS_MMIO_W32(0x040002bcu, (u32) (p >> 32));
    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & MATH_BUSY) != 0) {
    }
    return (s32) ((DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1u) >> 1);
}

/* Normalize *s into *d using the DIV and SQRT coprocessors in ARM order. */
static void vec_normalize(ds_ptr d, ds_ptr s) {
    s64 t = (s64) DS_FIELD_R(s32, s, 0) * DS_FIELD_R(s32, s, 0);
    s64 div;
    s32 sqrt;
    u64 p;
    t += (s64) DS_FIELD_R(s32, s, 4) * DS_FIELD_R(s32, s, 4);
    t += (s64) DS_FIELD_R(s32, s, 8) * DS_FIELD_R(s32, s, 8);

    DS_MMIO_W16(DS_REG_DIVCNT, DIV_MODE_64_64);
    DS_MMIO_W32(DS_REG_DIV_NUMER, 0u);
    DS_MMIO_W32(0x04000294u, 0x01000000u); /* 1 << 56 */
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32) t);
    DS_MMIO_W32(0x0400029cu, (u32) ((u64) t >> 32));

    p = (u64) t << 2;
    DS_MMIO_W16(DS_REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) p);
    DS_MMIO_W32(0x040002bcu, (u32) (p >> 32));

    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & MATH_BUSY) != 0) {
    }
    /* Subsequent literal-pool reuses in the ARM window (0x040002b4 at
       0x1cc and 0x04000280 at 0x1d4) go through the MMIO bridge
       functions so the enumerated DS_MMIO_* access list stays exact. */
    sqrt = (s32) ds_mmio_r32(DS_REG_SQRT_RESULT);
    while ((ds_mmio_r16(DS_REG_DIVCNT) & MATH_BUSY) != 0) {
    }
    div = (s64) (DS_MMIO_R32(DS_REG_DIV_RESULT) |
                 ((u64) DS_MMIO_R32(0x040002a4u) << 32));
    div *= sqrt;

    DS_FIELD_W(s32, d, 0, (s32) ((div * DS_FIELD_R(s32, s, 0) + (1LL << 44)) >> 45));
    DS_FIELD_W(s32, d, 4, (s32) ((div * DS_FIELD_R(s32, s, 4) + (1LL << 44)) >> 45));
    DS_FIELD_W(s32, d, 8, (s32) ((div * DS_FIELD_R(s32, s, 8) + (1LL << 44)) >> 45));
}

static void vec_scale(ds_ptr v, s32 scale) {
    DS_FIELD_W(s32, v, 0,
               (s32) (((s64) DS_FIELD_R(s32, v, 0) * scale + FX_HALF) >> FX_SHIFT));
    DS_FIELD_W(s32, v, 4,
               (s32) (((s64) DS_FIELD_R(s32, v, 4) * scale + FX_HALF) >> FX_SHIFT));
    DS_FIELD_W(s32, v, 8,
               (s32) (((s64) DS_FIELD_R(s32, v, 8) * scale + FX_HALF) >> FX_SHIFT));
}

void func_02049854(ds_ptr self_va) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr fx_va = ds_stack_alloc(4);
    ds_ptr d_va = ds_stack_alloc(12);
    ds_ptr group = DS_FIELD_R(ds_ptr, self_va, OFF_SELF_GROUP);
    ds_ptr entry = group + OFF_GROUP_ENTRIES +
                   ((u32) DS_FIELD_R(u8, group, OFF_GROUP_COUNT) - 1u) * ENTRY_SIZE;
    ds_ptr body = DS_FIELD_R(ds_ptr, entry, 0);
    ds_ptr a = body + (u32) OFF_BODY_A;
    ds_ptr b = body + (u32) OFF_BODY_B;
    ds_ptr owner;
    ds_ptr other;
    s32 len;
    s32 t;
    s32 scale;
    s32 tt;
    s32 dx, dy, dz;
    u8 kind;

    len = vec_dist(a, b);
    if (len < 0x1e000) {
        ds_stack_restore(mark);
        return;
    }
    t = len - 0x1e000;
    func_02007f24(fx_va, 0.005);
    tt = (s32) (((s64) t * t + FX_HALF) >> FX_SHIFT);
    scale = (s32) (((s64) DS_FIELD_R(s32, fx_va, 0) * tt + FX_HALF) >> FX_SHIFT);

    DS_FIELD_W(s32, d_va, 0, DS_FIELD_R(s32, b, 0) - DS_FIELD_R(s32, a, 0));
    DS_FIELD_W(s32, d_va, 4, DS_FIELD_R(s32, b, 4) - DS_FIELD_R(s32, a, 4));
    DS_FIELD_W(s32, d_va, 8, DS_FIELD_R(s32, b, 8) - DS_FIELD_R(s32, a, 8));
    if (DS_FIELD_R(s32, d_va, 0) == 0 && DS_FIELD_R(s32, d_va, 4) == 0 &&
        DS_FIELD_R(s32, d_va, 8) == 0) {
        DS_FIELD_W(s32, d_va, 0, DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0));
        DS_FIELD_W(s32, d_va, 4, DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4));
        DS_FIELD_W(s32, d_va, 8, DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8));
    } else {
        vec_normalize(d_va, d_va);
    }
    vec_scale(d_va, scale);

    owner = DS_FIELD_R(ds_ptr, group, OFF_GROUP_OWNER);
    if (DS_FIELD_R(u16, owner, OFF_ACTOR_STATE) != 2) {
        ds_stack_restore(mark);
        return;
    }
    kind = DS_FIELD_R(u8, owner, OFF_ACTOR_KIND);
    other = DS_FIELD_R(ds_ptr, self_va, OFF_SELF_OTHER);
    dx = DS_FIELD_R(s32, d_va, 0);
    dy = DS_FIELD_R(s32, d_va, 4);
    dz = DS_FIELD_R(s32, d_va, 8);

    if (kind == 0x54) {
        DS_FIELD_W(s32, other, OFF_ACTOR_VEL + 0, DS_FIELD_R(s32, other, OFF_ACTOR_VEL + 0) - dx);
        DS_FIELD_W(s32, other, OFF_ACTOR_VEL + 4, DS_FIELD_R(s32, other, OFF_ACTOR_VEL + 4) - dy);
        DS_FIELD_W(s32, other, OFF_ACTOR_VEL + 8, DS_FIELD_R(s32, other, OFF_ACTOR_VEL + 8) - dz);
    } else if (kind == 0x55) {
        DS_FIELD_W(s32, other, OFF_ACTOR_VEL + 0,
                   DS_FIELD_R(s32, other, OFF_ACTOR_VEL + 0) - (dx - (dx >> 2)));
        DS_FIELD_W(s32, other, OFF_ACTOR_VEL + 4,
                   DS_FIELD_R(s32, other, OFF_ACTOR_VEL + 4) - (dy - (dy >> 2)));
        DS_FIELD_W(s32, other, OFF_ACTOR_VEL + 8,
                   DS_FIELD_R(s32, other, OFF_ACTOR_VEL + 8) - (dz - (dz >> 2)));
        DS_FIELD_W(s32, owner, OFF_ACTOR_VEL + 0,
                   DS_FIELD_R(s32, owner, OFF_ACTOR_VEL + 0) + (dx >> 2));
        DS_FIELD_W(s32, owner, OFF_ACTOR_VEL + 4,
                   DS_FIELD_R(s32, owner, OFF_ACTOR_VEL + 4) + (dy >> 2));
        DS_FIELD_W(s32, owner, OFF_ACTOR_VEL + 8,
                   DS_FIELD_R(s32, owner, OFF_ACTOR_VEL + 8) + (dz >> 2));
    } else if (kind >= 0x54 && kind <= 0x63) {
        DS_FIELD_W(s32, other, OFF_ACTOR_VEL + 0,
                   DS_FIELD_R(s32, other, OFF_ACTOR_VEL + 0) - (dx >> 1));
        DS_FIELD_W(s32, other, OFF_ACTOR_VEL + 4,
                   DS_FIELD_R(s32, other, OFF_ACTOR_VEL + 4) - (dy >> 1));
        DS_FIELD_W(s32, other, OFF_ACTOR_VEL + 8,
                   DS_FIELD_R(s32, other, OFF_ACTOR_VEL + 8) - (dz >> 1));
        DS_FIELD_W(s32, owner, OFF_ACTOR_VEL + 0,
                   DS_FIELD_R(s32, owner, OFF_ACTOR_VEL + 0) + (dx >> 1));
        DS_FIELD_W(s32, owner, OFF_ACTOR_VEL + 4,
                   DS_FIELD_R(s32, owner, OFF_ACTOR_VEL + 4) + (dy >> 1));
        DS_FIELD_W(s32, owner, OFF_ACTOR_VEL + 8,
                   DS_FIELD_R(s32, owner, OFF_ACTOR_VEL + 8) + (dz >> 1));
    } else {
        DS_FIELD_W(s32, other, OFF_ACTOR_VEL + 0,
                   DS_FIELD_R(s32, other, OFF_ACTOR_VEL + 0) - (dx >> 3));
        DS_FIELD_W(s32, other, OFF_ACTOR_VEL + 4,
                   DS_FIELD_R(s32, other, OFF_ACTOR_VEL + 4) - (dy >> 3));
        DS_FIELD_W(s32, other, OFF_ACTOR_VEL + 8,
                   DS_FIELD_R(s32, other, OFF_ACTOR_VEL + 8) - (dz >> 3));
        DS_FIELD_W(s32, owner, OFF_ACTOR_VEL + 0,
                   DS_FIELD_R(s32, owner, OFF_ACTOR_VEL + 0) + (dx - (dx >> 3)));
        DS_FIELD_W(s32, owner, OFF_ACTOR_VEL + 4,
                   DS_FIELD_R(s32, owner, OFF_ACTOR_VEL + 4) + (dy - (dy >> 3)));
        DS_FIELD_W(s32, owner, OFF_ACTOR_VEL + 8,
                   DS_FIELD_R(s32, owner, OFF_ACTOR_VEL + 8) + (dz - (dz >> 3)));
    }
    ds_stack_restore(mark);
}
