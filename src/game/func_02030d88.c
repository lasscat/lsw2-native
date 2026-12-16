/* Converted from lsw2-cpp (func_02030d88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*VCall60Fn)(ds_ptr, ds_ptr, u16);

void func_02030d88(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr p;
    ds_ptr obj_20;
    ds_ptr tbl;
    u8 coef;
    s64 prod;
    s32 r6;
    u8 key;
    s32 r4v;
    s32 fxv;
    s32 q;
    s32 sumv;
    s32 num;
    s32 den;
    s32 d;
    s32 r5v;
    s32 g;
    s32 vcres;
    u32 low;
    u32 high;
    s32 sqrtres;
    s16 hv;
    s16 ang;
    s32 tmp;
    u16 cur;

    mark  = ds_stack_mark();
    frame = ds_stack_alloc(200u);
    p     = DS_FIELD_R(ds_ptr, arg0, 4u);

    coef = DS_FIELD_R(u8, DS_ADDR(data_020fec70), (u32)DS_FIELD_R(u8, p, 0x6bbu) * 12u);
    r4v  = DS_FIELD_R(s32, p, 0xc0u);
    prod = ((s64)((s32)coef << 12) * (s64)r4v) + 0x800;
    r6   = (s32)(prod >> 12);

    key = game_world_get_level_id(DS_ADDR(data_0210930c));
    if (key == 0x47u || key == 0x48u) {
        if (r6 < 0xa000) {
            r6 = 0xa000;
        }
    }

    obj_20 = DS_FIELD_R(ds_ptr, p, 0x20u);
    DS_FIELD_W(ds_ptr, frame, 144u, DS_ADDR(data_020fcd18));
    DS_FIELD_W(s32, frame, 148u, DS_FIELD_R(s32, obj_20, 4u));
    DS_FIELD_W(s32, frame, 152u, DS_FIELD_R(s32, obj_20, 8u));
    DS_FIELD_W(s32, frame, 156u, DS_FIELD_R(s32, obj_20, 12u));
    DS_FIELD_W(s32, frame, 160u, 0);
    DS_FIELD_W(s32, frame, 164u, 0);
    DS_FIELD_W(s32, frame, 168u, 0);
    DS_FIELD_W(s32, frame, 172u, 0);
    DS_FIELD_W(s32, frame, 176u, 0);
    func_0200af88(frame + 180u, -1);

    DS_FIELD_W(u8, frame, 182u, 0u);
    DS_FIELD_W(ds_ptr, frame, 144u, DS_ADDR(data_020fe438));
    DS_FIELD_W(s32, frame, 184u, 0);
    DS_FIELD_W(s32, frame, 188u, 0);
    DS_FIELD_W(s32, frame, 192u, 0);
    DS_FIELD_W(u8, frame, 181u, 5u);
    func_0204c594(frame + 144u, obj_20 + 20u);
    func_0204c6b8(frame + 120u, frame + 144u);

    DS_FIELD_W(s32, frame, 108u, 0);
    DS_FIELD_W(s32, frame, 112u, -r6);
    DS_FIELD_W(s32, frame, 116u, 0);
    tbl = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 104u);
    r4v = DS_FIELD_R(s32, tbl, 900u);
    if (DS_FIELD_R(s32, p, 100u) > 0) {
        func_02007f24(frame + 52u, 0.5);
        fxv = DS_FIELD_R(s32, frame, 52u);
        DS_FIELD_W(s32, frame, 28u, fxv);
    } else {
        func_02007f24(frame + 48u, 0.9);
        fxv = DS_FIELD_R(s32, frame, 48u);
        DS_FIELD_W(s32, frame, 24u, fxv);
    }
    prod = ((s64)DS_FIELD_R(s32, p, 100u) * (s64)fxv) + 0x800;
    q    = (s32)(prod >> 12);
    DS_FIELD_W(s32, p, 100u, q);

    func_01ff9188(frame + 56u, (ds_ptr)r4v, frame + 120u, frame + 108u);
    if (DS_FIELD_R(s32, frame, 60u) < 0x2000) {
        ds_ptr sub_tbl = DS_FIELD_R(ds_ptr, (ds_ptr)r4v, 4u);
        u32 idx = (u32)DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, frame, 56u), 0u);
        ds_ptr tri0 = sub_tbl + DS_FIELD_R(u32, sub_tbl, 16u) + idx * 12u;
        ds_ptr tri1;
        func_0204c7b0(frame + 92u, tri0);
        idx = (u32)DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, frame, 56u), 0u);
        tri1 = sub_tbl + DS_FIELD_R(u32, sub_tbl, 16u) + idx * 12u;
        func_0204c7b0(frame + 64u, tri1);
        func_0204e5a0(frame + 44u, frame + 120u, frame + 64u);

        r5v  = DS_FIELD_R(s32, frame, 100u);
        sumv = r6 + DS_FIELD_R(s32, frame, 44u);
        prod = ((s64)sumv * (s64)sumv) + 0x800;
        num  = (s32)(prod >> 12);
        num  = (s32)(((s64)num * 0x2000 + 0x800) >> 12);
        prod = ((s64)r6 * (s64)r6) + 0x800;
        den  = (s32)(prod >> 12);
        d    = FX_Div(num, den);

        g = DS_FIELD_R(s32, DS_ADDR(data_020fdd60), 0u);
        if (r5v >= g) {
            q = DS_FIELD_R(s32, p, 100u) + d;
            DS_FIELD_W(s32, p, 100u, q);
            if (q > 0x1000) {
                DS_FIELD_W(s32, p, 100u, 0x1000);
            }
        } else if (DS_FIELD_R(s32, p, 100u) < 0) {
            q = DS_FIELD_R(s32, p, 100u) + d;
            DS_FIELD_W(s32, p, 100u, q);
            if (q > 0) {
                DS_FIELD_W(s32, p, 100u, 0);
            }
        }
    }

    DS_FIELD_W(u16, frame, 18u, 0u);
    DS_FIELD_W(s32, frame, 80u, 0);
    DS_FIELD_W(s32, frame, 84u, 0);
    DS_FIELD_W(s32, frame, 88u, 0);
    DS_VCALL(p, 60u, VCall60Fn, frame + 40u, p,
             DS_FIELD_R(u16, p + 256u, 130u));
    vcres = DS_FIELD_R(s32, frame, 40u);

    g    = DS_FIELD_R(s32, DS_ADDR(data_02101b70), 0u);
    prod = ((s64)vcres * (s64)g) + 0x800;
    r4v  = (s32)(prod >> 12);
    func_02007f24(frame + 32u, 0.5);
    fxv  = DS_FIELD_R(s32, frame, 32u);
    prod = ((s64)r4v * (s64)fxv) + 0x800;
    q    = (s32)(prod >> 12);
    DS_FIELD_W(s32, frame, 36u, q);

    ang = 0;
    if (func_0200aef8(p + 96u, frame + 80u, q) == 0) {
        prod = ((s64)DS_FIELD_R(s32, p, 104u) * (s64)DS_FIELD_R(s32, p, 104u)) +
               ((s64)DS_FIELD_R(s32, p, 96u) * (s64)DS_FIELD_R(s32, p, 96u));
        high = (u32)((u64)prod >> 32);
        low  = (u32)(u64)prod;

        DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
        DS_MMIO_W32(DS_REG_SQRT_PARAM, low << 2);
        DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (high << 2) | (low >> 30));
        while ((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) != 0u) {
        }
        sqrtres = (s32)DS_MMIO_R32(DS_REG_SQRT_RESULT);

        DS_FIELD_W(s32, frame, 20u, DS_FIELD_R(s32, p, 100u));
        hv  = func_020985d8(DS_FIELD_R(s32, p, 100u), (s32)((u32)sqrtres + 1u) >> 1);
        ang = (s16)(u16)(-(s32)hv);
    }
    if ((s32)ang < -0x2000) {
        ang = (s16)-0x2000;
    } else if ((s32)ang > 0x2000) {
        ang = (s16)0x2000;
    }

    DS_FIELD_W(u16, frame, 8u, 0x38eu);
    DS_FIELD_W(u16, frame, 16u, DS_FIELD_R(u16, p, 200u));
    tmp = (s32)(u16)ang;
    func_02098504(frame + 16u, (u16)tmp, 0x38eu);

    cur = DS_FIELD_R(u16, frame, 16u);
    if (DS_FIELD_R(u16, p, 200u) != cur) {
        DS_FIELD_W(u16, p, 200u, cur);
        DS_FIELD_W(u8, p, 208u, 1u);
    }

    ds_stack_restore(mark);
}
