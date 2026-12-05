/* Converted from lsw2-cpp (func_020473a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity473A8 to DS_VCALL */

static inline f64 ds_f64_from_bits(u32 lo, u32 hi) {
    union {
        u64 u;
        f64 d;
    } cvt;
    cvt.u = ((u64)hi << 32) | (u64)lo;
    return cvt.d;
}

void func_020473a8(ds_ptr obj, s32 arg1) {
    ds_ptr ent     = DS_FIELD_R(ds_ptr, obj, 4u);
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr tmp_va  = ds_stack_alloc(4u);
    s32 scale;
    s16 ax;
    s16 ay;

    DS_FIELD_R(u32, ent, 0x8u) &= ~0x200u;
    if (arg1 != 0) {
        s32 value;
        s32 value2;
        /* ARM: 0x3fe33333_33333333 (0.6) */
        func_02007f24(tmp_va, ds_f64_from_bits(0x33333333u, 0x3fe33333u));
        value = DS_FIELD_R(s32, tmp_va, 0u);
        if (DS_FIELD_R(s32, ent, 0x64u) >= value) {
            ds_stack_restore(sp_mark);
            return;
        }
        if (DS_FIELD_R(u8, obj, 0x16u) == 0x16u) {
            ds_stack_restore(sp_mark);
            return;
        }
        if (DS_FIELD_R(u8, obj, 0x16u) == 0x17u) {
            ds_stack_restore(sp_mark);
            return;
        }
        /* ARM: 0x3fe33333_33333333 (0.6) */
        func_02007f24(tmp_va, ds_f64_from_bits(0x33333333u, 0x3fe33333u));
        value2 = DS_FIELD_R(s32, tmp_va, 0u);
        DS_FIELD_W(s32, ent, 0x64u, value2);
        ds_stack_restore(sp_mark);
        return;
    }

    if ((u32)((DS_FIELD_R(u8, obj, 0x16u) + 0xeau) & 0xffu) <= 1u) {
        s64 sum = (s64)DS_FIELD_R(s32, ent, 0x60u) * DS_FIELD_R(s32, ent, 0x60u) +
                  (s64)DS_FIELD_R(s32, ent, 0x68u) * DS_FIELD_R(s32, ent, 0x68u);
        s32 count;
        s32 half;
        s32 unit;
        DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
        DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)sum << 2);
        while (DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) {
        }
        count = (s32)DS_MMIO_R32(DS_REG_SQRT_RESULT);
        half  = (count + 1) >> 1;
        /* ARM: 0x3fe99999_9999999a (0.8) */
        func_02007f24(tmp_va, ds_f64_from_bits(0x9999999au, 0x3fe99999u));
        unit  = DS_FIELD_R(s32, tmp_va, 0u);
        scale = (s32)(((s64)half * unit + 0x800) >> 12);
    } else {
        /* Slot 0x3c returns LookupResult via hidden sret pointer in r0. */
        DS_VCALL(ent, 0x3cu, void (*)(ds_ptr, ds_ptr, u32), tmp_va, ent, 0xf5u);
        scale = DS_FIELD_R(s32, tmp_va, 0u);
    }

    ax = DS_PTR(s16, DS_ADDR(data_020f88c4))[(DS_FIELD_R(u16, ent, 0xcau) >> 4) * 2];
    ay = DS_PTR(s16, DS_ADDR(data_020f88c4))[(DS_FIELD_R(u16, ent, 0xcau) >> 4) * 2 + 1];
    DS_FIELD_W(s32, ent, 0x60u, (s32)(((s64)scale * ax + 0x800) >> 12));
    DS_FIELD_W(s32, ent, 0x68u, (s32)(((s64)scale * ay + 0x800) >> 12));
    ds_stack_restore(sp_mark);
}
