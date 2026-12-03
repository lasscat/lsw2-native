/* Converted from lsw2-cpp (func_0204bd88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

static inline s16 TAB(s32 i) {
    return *(s16 *) (DS_ADDR(data_020f88c4) + i * 2);
}

typedef struct {
    u16 v[4];} Rot;

static inline void rot_mtx(s32 *m, Rot r) {
    s32 i2 = (r.v[3] >> 4) * 2;
    func_020c8228(m, TAB(i2), TAB(i2 + 1));
}

static inline u16 deg_to_ang(s32 d) {
    return (u16) (((s64) d * 0xB60B60B60BLL + 0x80000000000LL) >> 44);
}

void func_0204bd88(ds_ptr arg0) {
    Rot r;
    s32 m[9];
    s32 m2[9];
    s32 i2;
    s16 sn;
    s16 cs;
    s32 *flags;
    s32 sel;
    s32 idx;
    void *p;
    void *q;
    void *obj;

    p = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 4), 0x2C);
    if (DS_FIELD_R(s32, arg0, 8) & 0x10) {
        sel = DS_FIELD_R(u8, arg0, 0xAE);
    } else {
        sel = -1;
    }
    if (DS_FIELD_R(s8, p, 0x14) == sel) {
        obj = DS_FIELD_R(ds_ptr, arg0, 0xB4);
        *(s32 *) obj &= ~2;
        idx = deg_to_ang(DS_FIELD_R(s32, p, 0x18));
        idx = idx >> 4;
        i2  = idx * 2;
        sn  = TAB(i2);
        cs  = TAB(i2 + 1);
        if (DS_FIELD_R(u16, (u8 *) DS_FIELD_R(ds_ptr, p, 0x10) + 0x200, 0x12) == 0x5D ||
            DS_FIELD_R(u16, (u8 *) DS_FIELD_R(ds_ptr, p, 0x10) + 0x200, 0x12) == 0x68) {
            func_020c8228(m, sn, cs);
        } else {
            func_020c8244(m, sn, cs);
        }
        q = (u8 *) obj + 0x28;
        func_020c8260(m, q, q);
    }
    if (DS_FIELD_R(s32, arg0, 8) & 0x10) {
        sel = DS_FIELD_R(u8, arg0, 0xAE);
    } else {
        sel = -1;
    }
    if (DS_FIELD_R(s8, p, 0x15) != sel) {
        return;
    }
    DS_FIELD_W(u16, &r, 6, deg_to_ang(DS_FIELD_R(s32, p, 0x1C)));
    if (DS_FIELD_R(u16, (u8 *) DS_FIELD_R(ds_ptr, p, 0x10) + 0x200, 0x12) == 0x166) {
        DS_FIELD_W(u16, &r, 4, -DS_FIELD_R(u16, &r, 6));
        DS_FIELD_W(u16, &r, 2, DS_FIELD_R(u16, &r, 6));
        DS_FIELD_W(u16, &r, 0, DS_FIELD_R(u16, &r, 4));
        DS_FIELD_W(u16, &r, 6, DS_FIELD_R(u16, &r, 0));
    }
    i2  = (DS_FIELD_R(u16, &r, 6) >> 4) * 2;
    obj = DS_FIELD_R(ds_ptr, arg0, 0xB4);
    func_020c8228(m2, TAB(i2), TAB(i2 + 1));
    q = (u8 *) obj + 0x28;
    func_020c8260(m2, q, q);
}
