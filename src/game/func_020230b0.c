/* Converted from lsw2-cpp (func_020230b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Triple {
    s32 a, b, c;} Triple;
typedef struct Sub {
    u8 pad[0x10];
    u16 f210;
    u16 f212;} Sub;

typedef struct Obj {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v24(s32, s32, s32, s32);
    u8 pad04[4];
    u32 f08;
    u8 pad0c[0x20 - 0x0c];
    ds_ptr f20;
    u8 pad24[0x60 - 0x24];
    s32 f60, f64, f68;
    u8 pad6c[0xb0 - 0x6c];
    s32 fb0, fb4, fb8;
    u8 padbc[0x194 - 0xbc];
    s32 f194;
    u8 pad198[0x200 - 0x198];
    Sub f200;
    u8 f214;
    u8 pad215[0x21c - 0x215];
    s32 f21c;
    s32 f220;
    ds_ptr f224;} Obj;

void func_020230b0(ds_ptr obj_va, ds_ptr arg1) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    void *t = *arg1;
    void *p;
    u16 v;
    s32 hw, hh, cx, cy, cz, x1, x2, z;

    if (t == 0) {
        return;
    }
    p  = (void *) obj->f20;
    hw = DS_FIELD_R(s32, p, 0x28);
    hh = DS_FIELD_R(s32, p, 0x30);
    cx = obj->fb0;
    cy = obj->fb8;
    cz = obj->fb4;
    x1 = DS_FIELD_R(s32, t, 0xb0);
    z  = DS_FIELD_R(s32, t, 0xb4);
    x2 = DS_FIELD_R(s32, t, 0xb8);

    if (DS_FIELD_R(u16, t, 0xc) != 1) {
        if (DS_FIELD_R(u16, t, 0xc) != 4) {
            return;
        }
        v = DS_FIELD_R(u16, t, 0x212);
        if (v == 0x56) {
            obj->f194 = 0;
            func_02001990(*arg1, 0);
            obj->f224 = t;
            return;
        }
        if (v == 0x12f && obj->f200.f212 == 0x130) {
            obj->f194 = 0;
            func_02001990(*arg1, 0);
            obj->f224 = t;
            return;
        }
        if (v == 0xa9 && obj->f200.f212 == 0xa8) {
            obj->f200.f210 |= 1;
            obj->f194 = 0;
            func_02001990(t, 0);
            obj->f224 = t;
            return;
        }
        if (v == 0x8d && obj->f200.f212 == 0x8c) {
            obj->f200.f210 |= 1;
            obj->f194 = 0;
            func_02001990(*arg1, 0);
            obj->f224 = t;
            return;
        }
        if (v == 0x7d && obj->f200.f212 == 0x6e) {
            obj->v24(0x33, 0, 1, 0);
            obj->f214 = 0x1a;
            obj->f200.f210 |= 1;
            obj->f194 = 0;
            func_02001990(*arg1, 0);
            obj->f224 = t;
            obj->f08 &= ~0x120;
            if ((void *) &obj->f60 != (void *) DS_ADDR(data_020ff9b4)) {
                obj->f60 = DS_GLOBAL(Triple, data_020ff9b4).a;
                obj->f64 = DS_GLOBAL(Triple, data_020ff9b4).b;
                obj->f68 = DS_GLOBAL(Triple, data_020ff9b4).c;
            }
            return;
        }
        return;
    }
    if (func_0204a880((u8 *) t + 0x5ce) == 0) {
        return;
    }
    if (x1 >= cx + hw && x2 >= cy + hh) {
        return;
    }
    if (x1 <= cx - hw && x2 >= cy + hh) {
        return;
    }
    if (x1 <= cx - hw && x2 <= cy - hh) {
        return;
    }
    if (x1 >= cx + hw && x2 <= cy - hh) {
        return;
    }
    if (x1 <= cx + hw && x2 <= cy + hh) {
        if (x1 >= cx - hw && x2 >= cy - hh) {
            return;
        }
    }
    if (z >= cz + 0x3000) {
        return;
    }
    obj->f21c = obj->f21c + 1;
    obj->f220 = (s32) *arg1;
}
