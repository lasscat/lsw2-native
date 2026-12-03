/* Converted from lsw2-cpp (func_02044bac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 v;} Word;

typedef struct {
    u8 pad0[0x1C];
    ds_ptr cur;
    u8 pad20[4];
    ds_ptr tbl;} Sub;
typedef struct {
    u8 pad0[0x5E0];
    Sub sub;} Obj;

void func_02044bac(ds_ptr arg0) {
    Word w;
    s32 result = 0;
    s32 flag   = 0;
    s32 a, b, c, d;
    Word e;
    s32 thr;
    s32 big;
    s32 type;
    s32 t;
    void *p;
    void *q;
    Obj *o;

    p = DS_FIELD_R(ds_ptr, arg0, 4);
    if (DS_FIELD_R(u8, p, 0x698) != 0) {
        w.v = 0x8000;
        if (func_0201eec4((s8 *) p + 0xB0, arg0 + 0x18, w) != 0) {
            flag = 1;
        }
    }
    if (flag != 0) {
        result = 1;
    } else {
        p = DS_FIELD_R(ds_ptr, arg0, 4);
        if (DS_FIELD_R(u8, p, 0x696) == 0) {
            result = 1;
        } else if (DS_FIELD_R(u8, arg0, 0x24) != 0 && DS_FIELD_R(s32, p, 0x5FC) != 0) {
            if (func_0202cb44((s8 *) p + 0x5E0) != 0) {
                o    = DS_FIELD_R(ds_ptr, arg0, 4);
                a    = 0;
                q    = o->sub.cur;
                thr  = DS_FIELD_R(s32, o->sub.tbl, 8);
                type = DS_FIELD_R(u8, q, 9);
                if ((u32) (type - 4) <= 0x10 && ((1 << (type - 4)) & 0x18001)) {
                    a = 1;
                }
                b = (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, o, 0x5FC), 8) == 4);
                func_0202cbd4(&c, DS_FIELD_R(ds_ptr, o, 0x5FC));
                if (thr <= c) {
                    if (a != 0) {
                        result = 1;
                    }
                }
                if (result == 0 && b == 0) {
                    func_0202cbf4(&d, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 4), 0x5FC));
                    big = thr < d;
                    t   = func_0202c59c((s8 *) DS_FIELD_R(ds_ptr, arg0, 4) + 0x5E0, (s32) (arg0 + 0x10),
                                        (s32) (arg0 + 0x14));
                    if (big) {
                        if (t != 0) {
                            if (a != 0) {
                                result = 1;
                            }
                        } else if (a != 0) {
                            func_0202cbf4(&e.v, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 4), 0x5FC));
                            if (FX_Div(e, 0x2000) - thr > 0) { // FAKE: struct-typed numerator, see FX_Div decl
                                result = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    if (result != 0) {
        if (DS_FIELD_R(u8, arg0, 0x25) != 0) {
            func_020675d8((s8 *) DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) +
                              0x28,
                          DS_FIELD_R(u8, arg0, 0x25));
        }
        p = DS_FIELD_R(ds_ptr, arg0, 4);
        DS_FIELD_R(u32, p, 8) |= 0x200;
        {
            Vec3 *dst = (Vec3 *) ((s8 *) DS_FIELD_R(ds_ptr, arg0, 4) + 0x60);
            if (dst != DS_ADDR(data_020ff9b4)) {
                dst->x = DS_GLOBAL(Vec3, data_020ff9b4).x;
                dst->y = DS_GLOBAL(Vec3, data_020ff9b4).y;
                dst->z = DS_GLOBAL(Vec3, data_020ff9b4).z;
            }
        }
        p = DS_FIELD_R(ds_ptr, arg0, 4);
        func_02004b68(p, 1, p, 2);
        DS_FIELD_R(u8, arg0, 0xC) |= 1;
    } else {
        p = DS_FIELD_R(ds_ptr, arg0, 4);
        func_0204a62c((s8 *) p + 0x5CE, p);
    }
}
