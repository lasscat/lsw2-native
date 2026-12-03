/* Converted from lsw2-cpp (func_020380e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} V3;

void func_020380e4(ds_ptr this) {
    V3 v;
    V3 w;
    u8 sp4[4];
    void *o = DS_FIELD_R(ds_ptr, this, 0x4);
    void *r5;
    s16 *q;
    u16 a;
    u16 b;
    u16 c;
    u8 fl;
    s32 t0, t1, t2;

    func_0200ee24(o);
    func_0200e8f0(o, 0);
    if (DS_FIELD_R(u8, o, 0x5da) == DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a)) {
        func_020aa84c(func_020aaeb4(), (s32 *) ((u8 *) o + 0xb0));
    }
    v.x = DS_FIELD_R(s32, o, 0x6a0);
    v.y = DS_FIELD_R(s32, o, 0x6a4);
    v.z = DS_FIELD_R(s32, o, 0x6a8);
    if (func_02093fd0(func_020917b4(DS_ADDR(data_0210930c))) == 0x11) {
        q   = *(s16 **) func_0206704c(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38c));
        t2  = q[2] << 12;
        t1  = q[1] << 12;
        t0  = q[0] << 12;
        w.x = t0;
        w.y = t1;
        w.z = t2;
        if ((s32 *) &v != (s32 *) &w) {
            v.x = t0;
            v.y = t1;
            v.z = t2;
        }
        func_020a3458(func_020aaeb4(), 1);
    }
    r5 = func_02091b88(DS_ADDR(data_0210930c), DS_FIELD_R(u8, o, 0x5da), DS_FIELD_R(u8, o, 0x6bb), &v, 0);
    if ((s32 *) ((u8 *) r5 + 0x6a0) != (s32 *) ((u8 *) o + 0x6a0)) {
        DS_FIELD_W(s32, r5, 0x6a0, DS_FIELD_R(s32, o, 0x6a0));
        DS_FIELD_W(s32, r5, 0x6a4, DS_FIELD_R(s32, o, 0x6a4));
        DS_FIELD_W(s32, r5, 0x6a8, DS_FIELD_R(s32, o, 0x6a8));
    }
    DS_FIELD_W(u8, r5, 0x6be, 0x53);
    func_0200b938((s32) ((u8 *) r5 + 0x69c), 2);
    a                        = DS_FIELD_R(u16, o, 0xca);
    b                        = DS_FIELD_R(u16, r5, 0xca);
    DS_FIELD_W(u16, sp4, 2, a);
    if (b != a) {
        DS_FIELD_W(u16, r5, 0xca, a);
        DS_FIELD_W(u8, r5, 0xd0, 1);
    }
    c                           = DS_FIELD_R(u16, o, 0x6b4);
    DS_FIELD_W(u16, r5, 0x6b4, c);
    DS_FIELD_W(u8, r5, 0x6bf, 0x1e);
    DS_FIELD_R(s32, r5, 0x8) &= ~1;
    DS_FIELD_W(u8, r5, 0x5d6, 1);
    DS_FIELD_W(s32, r5, 0x84, 0x1d);
    fl                         = DS_FIELD_R(u8, o, 0x6c4);
    DS_FIELD_W(u16, sp4, 0, c);
    if (!(fl & 2)) {
        func_02004b00(r5);
    }
    {
        void *p  = DS_FIELD_R(ds_ptr, o, 0x5f8);
        void *q2 = DS_FIELD_R(ds_ptr, r5, 0x5f8);
        if ((p != NULL) && (q2 != NULL) && (DS_FIELD_R(u8, p, 0xe) == 1) && (DS_FIELD_R(u8, q2, 0xe) == 1)) {
            func_02048a54(q2, DS_FIELD_R(u8, p, 0x30));
            DS_FIELD_W(u8, q2, 0x1c, DS_FIELD_R(u8, p, 0x1c));
        }
    }
    DS_FIELD_W(ds_ptr, this, 0x14, r5);
    DS_FIELD_W(u16, this, 0x10, 0x14);
}
