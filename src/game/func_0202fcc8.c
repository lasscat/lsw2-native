/* Converted from lsw2-cpp (func_0202fcc8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct Inner {
    u8 pad0[0x04];
    Vec3 pos;
} Inner;

typedef struct Target {
    u8 pad0[0x20];
    ds_ptr link;
    u8 pad1[0x8c];
    Vec3 pos;
} Target;

/* Only slot 0x44 is called here; the earlier virtuals keep the observed slot position. */
typedef struct Obj {
    ds_ptr vtable;
    u8 pad0[0x5c];
    Vec3 vel;
    u8 pad1[0x44];
    Vec3 pos;
    u8 pad2[0x0e];
    u16 angle;
    u8 pad3[0x50e];
    u8 f5da;
} Obj;

typedef struct Owner {
    u8 pad0[4];
    ds_ptr obj;
} Owner;

void func_0202fcc8(ds_ptr arg0_va, ds_ptr arg1) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr k_va = ds_stack_alloc(4u);
    ds_ptr obj = DS_FIELD_R(ds_ptr, arg0_va, 0x04u);
    ds_ptr vres, r, link, p;
    Vec3 pos, dv, out;
    s32 k, q, d, i, j, s, c, half;
    s64 t;
    u16 angle;

    vres = DS_VCALL(obj, 0x44u, ds_ptr (*)(ds_ptr), obj);
    r = func_02010c6c(obj, 7, 0, (s32)vres,
                      (s32)DS_FIELD_R(u8, obj, 0x5dau),
                      (ds_ptr)(obj + 0xb0u), arg1, 0u);
    if (r == 0u) {
        ds_stack_restore(mark);
        return;
    }

    if (arg1 != 0u) {
        pos.x = DS_FIELD_R(s32, arg1, 0xb0u);
        pos.y = DS_FIELD_R(s32, arg1, 0xb4u);
        pos.z = DS_FIELD_R(s32, arg1, 0xb8u);
        link = DS_FIELD_R(ds_ptr, arg1, 0x20u);
        if (link != 0u && DS_FIELD_R(u8, link, 0x26u) != 0u) {
            if (&pos.x != DS_FIELD_PTR(s32, link, 0x04u)) {
                pos.x = DS_FIELD_R(s32, link, 0x04u);
                pos.y = DS_FIELD_R(s32, link, 0x08u);
                pos.z = DS_FIELD_R(s32, link, 0x0cu);
            }
        }
        dv.x = pos.x - DS_FIELD_R(s32, r, 0xb0u);
        dv.y = pos.y - DS_FIELD_R(s32, r, 0xb4u);
        dv.z = pos.z - DS_FIELD_R(s32, r, 0xb8u);
        angle = DS_FIELD_R(u16, r, 0xcau);

        func_02007f24(k_va, 0.115);
        k = DS_FIELD_R(s32, k_va, 0u);
        q = FX_Sqrt(FX_Div((s32)(((s64)dv.y * 0x2000 + 0x800) >> 12), -k));
        if (q < 0x1000) {
            q = 0x1000;
        }

        t = (s64)dv.x * dv.x;
        t += (s64)dv.y * dv.y;
        t += (s64)dv.z * dv.z;
        half = (s32)((u32)(s32)ds_hw_sqrt64((u64)t << 2) + 1u);
        d = FX_Div(half >> 1, q);
        {
            s32 lim = (s32)((u32)DS_FIELD_R(u8, DS_ADDR(data_020f4d0c), 0x58u) << 10);
            if (d > lim) {
                d = lim;
            }
        }

        i = (angle >> 4) << 1;
        j = i + 1;
        s = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)i * 2u);
        c = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)j * 2u);
        out.x = (s32)(((s64)d * s + 0x800) >> 12);
        out.y = 0;
        out.z = (s32)(((s64)d * c + 0x800) >> 12);
        if (&out.x != DS_FIELD_PTR(s32, r, 0x60u)) {
            DS_FIELD_W(s32, r, 0x60u, out.x);
            DS_FIELD_W(s32, r, 0x64u, out.y);
            DS_FIELD_W(s32, r, 0x68u, out.z);
        }
    } else {
        p = DS_FIELD_R(ds_ptr, arg0_va, 0x04u);
        DS_FIELD_W(s32, r, 0x60u, DS_FIELD_R(s32, r, 0x60u) + DS_FIELD_R(s32, p, 0x60u));
        DS_FIELD_W(s32, r, 0x64u, DS_FIELD_R(s32, r, 0x64u) + DS_FIELD_R(s32, p, 0x64u));
        DS_FIELD_W(s32, r, 0x68u, DS_FIELD_R(s32, r, 0x68u) + DS_FIELD_R(s32, p, 0x68u));
    }
    ds_stack_restore(mark);
}
