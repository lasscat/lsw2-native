/* Pure C11 conversion of func_0203095c verified against ARM9 (0x0203095c..0x02030d88). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

static inline f64 ds_f64_from_bits(u32 lo, u32 hi) {
    union {
        u64 u;
        f64 d;
    } cvt;
    cvt.u = ((u64)hi << 32) | (u64)lo;
    return cvt.d;
}

void func_0203095c(ds_ptr arg0, u32 arg1, s32 arg2) {
    ds_ptr ent_va = DS_FIELD_R(ds_ptr, arg0, 4u);
    ds_ptr sp_mark;
    ds_ptr sp4_va;
    ds_ptr sp8_va;
    ds_ptr spc_va;
    ds_ptr sp10_va;
    u16 ang;
    s32 r1t;
    s32 idx;
    const s16 *trig;
    s16 s_val;
    s16 c_val;
    s32 vx;
    s32 vz;
    s32 saved_y;
    s32 sc8;
    s32 scc;
    Vec3 tmp_v;

    if (DS_FIELD_R(u8, ent_va, 0x6bbu) == 0x56u) {
        if (DS_FIELD_R(u16, ent_va, 0x182u) != 7u) {
            DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, s32, u32, u32, u32), ent_va, 7, 1u, 1u, 0u);
        }
    } else if (arg2 < 0) {
        if (DS_FIELD_R(u16, ent_va, 0x182u) == 0x2fu &&
            ((DS_FIELD_R(u16, ent_va, 0x14eu) >> 1) & 1u) != 1u) {
            DS_FIELD_R(u16, ent_va, 0x14eu) |= 8u;
            ent_va = DS_FIELD_R(ds_ptr, arg0, 4u);
            DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, s32, u32, u32, u32), ent_va, 0x2f, 0u, 0u, 1u);
        } else {
            DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, s32, u32, u32, u32), ent_va, 0x30, 0u, 0u, 0u);
        }
    } else if (arg2 > 0) {
        if (DS_FIELD_R(u16, ent_va, 0x182u) == 0x30u &&
            ((DS_FIELD_R(u16, ent_va, 0x14eu) >> 1) & 1u) != 1u) {
            DS_FIELD_R(u16, ent_va, 0x14eu) |= 8u;
            ent_va = DS_FIELD_R(ds_ptr, arg0, 4u);
            DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, s32, u32, u32, u32), ent_va, 0x30, 0u, 0u, 1u);
        } else {
            DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, s32, u32, u32, u32), ent_va, 0x2f, 0u, 0u, 0u);
        }
    } else {
        u16 state = DS_FIELD_R(u16, ent_va, 0x182u);
        u16 f4e   = DS_FIELD_R(u16, ent_va, 0x14eu);
        u32 b1    = (f4e >> 1) & 1u;
        u32 b3    = (f4e >> 3) & 1u;

        if ((state == 0x2fu || state == 0x30u) && !(b1 == 1u && b3 == 1u)) {
            DS_FIELD_W(u16, ent_va, 0x14eu, (u16)(f4e | 8u));
            ent_va = DS_FIELD_R(ds_ptr, arg0, 4u);
            DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, s32, u32, u32, u32),
                     ent_va, (s32)DS_FIELD_R(u16, ent_va, 0x182u), 0u, 0u, 1u);
        } else if (arg1 != 0u) {
            DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, s32, u32, u32, u32), ent_va, 6, 0u, 0u, 0u);
            if (state == 0x2fu || state == 0x30u || state == 0x32u) {
                func_0209f9d8(DS_FIELD_R(ds_ptr, arg0, 4u) + 0xd4u);
            }
        } else if (state == 0xbu && !(b1 == 1u && b3 == 1u)) {
            DS_FIELD_W(u16, ent_va, 0x14eu, (u16)(f4e | 8u));
            ent_va = DS_FIELD_R(ds_ptr, arg0, 4u);
            DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, s32, u32, u32, u32),
                     ent_va, (s32)DS_FIELD_R(u16, ent_va, 0x182u), 0u, 0u, 1u);
        } else {
            DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, s32, u32, u32, u32), ent_va, 0, 1u, 0u, 0u);
        }
    }

    sp_mark = ds_stack_mark();
    sp4_va  = ds_stack_alloc(4u);
    sp8_va  = ds_stack_alloc(4u);
    spc_va  = ds_stack_alloc(4u);
    sp10_va = ds_stack_alloc((u32)sizeof(Vec3));

    ent_va  = DS_FIELD_R(ds_ptr, arg0, 4u);
    ang     = DS_FIELD_R(u16, ent_va, 0xcau);
    r1t     = DS_FIELD_R(s32, arg0, 0x10u);
    idx     = (s32)ang >> 4;
    trig    = DS_PTR(s16, DS_ADDR(data_020f88c4));
    s_val   = trig[idx * 2];
    c_val   = trig[idx * 2 + 1];
    vz      = (s32)(((s64)r1t * (s64)s_val + 0x800) >> 12);
    vx      = (s32)(((s64)r1t * (s64)c_val + 0x800) >> 12);
    saved_y = DS_FIELD_R(s32, ent_va, 0x64u);

    /* ARM: 0x3fd00000_00000000 (0.25) */
    func_02007f24(sp8_va, ds_f64_from_bits(0x00000000u, 0x3fd00000u));
    sc8 = DS_FIELD_R(s32, sp8_va, 0u);
    vz  = (s32)(((s64)vz * (s64)sc8 + 0x800) >> 12);
    vx  = (s32)(((s64)vx * (s64)sc8 + 0x800) >> 12);

    /* ARM: 0x3fe80000_00000000 (0.75) */
    func_02007f24(spc_va, ds_f64_from_bits(0x00000000u, 0x3fe80000u));

    ent_va  = DS_FIELD_R(ds_ptr, arg0, 4u);
    scc     = DS_FIELD_R(s32, spc_va, 0u);
    tmp_v.x = (s32)(((s64)DS_FIELD_R(s32, ent_va, 0x60u) * (s64)scc + 0x800) >> 12) + vx;
    tmp_v.y = (s32)(((s64)DS_FIELD_R(s32, ent_va, 0x64u) * (s64)scc + 0x800) >> 12);
    tmp_v.z = (s32)(((s64)DS_FIELD_R(s32, ent_va, 0x68u) * (s64)scc + 0x800) >> 12) + vz;
    if (ent_va + 0x60u != sp10_va) {
        DS_FIELD_W(Vec3, ent_va, 0x60u, tmp_v);
    }
    DS_FIELD_W(Vec3, sp10_va, 0u, tmp_v);

    ent_va = DS_FIELD_R(ds_ptr, arg0, 4u);
    func_020111c4(sp4_va, ent_va + 0x60u);
    if (DS_FIELD_R(s32, sp4_va, 0u) < 32) {
        ent_va = DS_FIELD_R(ds_ptr, arg0, 4u);
        if (ent_va + 0x60u != DS_ADDR(data_020ff9b4)) {
            DS_FIELD_W(Vec3, ent_va, 0x60u, DS_GLOBAL(Vec3, data_020ff9b4));
        }
    }

    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, arg0, 4u), 0x64u, saved_y);
    ds_stack_restore(sp_mark);
    func_02030d88(arg0);
}
