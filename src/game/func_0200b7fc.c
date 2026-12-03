/* Converted from lsw2-cpp (func_0200b7fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 f00[0x48];} S;

typedef struct {
    u8 f00[0xe];
    u8 f0e;} V;

typedef struct {
    u8 f00[0x5f8];
    ds_ptr f5f8;} Big;

typedef struct {
    u8 f00[0x8];
    u32 f08;
    u8 f0c[0xc8];
    ds_ptr fd4;
    u8 fd8[0x1a];
    u8 ff2;
    u8 ff3;
    u8 ff4;
    u8 ff5;} Obj;

ds_ptr func_0200b7fc(ds_ptr obj_va, ds_ptr a1, u16 a2, s32 a3, ...) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    Big *p = func_0205e80c(0x6f8, 0, 4);

    if (p != 0) {
        u16 buf[4];
        u32 arr[3];
        S s;

        buf[0] = 0;
        buf[1] = *(u16 *) &a2;
        buf[2] = 0;
        arr[0] = 0x1000;
        arr[1] = 0x1000;
        arr[2] = 0x1000;
        func_020accac(&s, a1, buf, arr);
        {
            s32 flag = 1;
            S *ps    = &s;

            if (obj->f08 & 0x80000000) {
                flag = 0;
            }
            p = func_020029c4(p, 2, obj->ff3, flag, ps);
        }
    }
    func_020043f4(p);
    if ((u8) (obj->ff3 + 0xa1) <= 1) {
        V *v = p->f5f8;

        if (v != 0 && v->f0e == 3) {
            switch (obj->ff5) {
                case 0:
                    func_020351c0(v, obj->fd4, a3);
                    func_020344e0(v, 0);
                    break;
                case 1:
                    func_02034f88(v, obj->ff2, 1, 1);
                    func_020344e8(v, 1);
                    break;
            }
        }
    }
    return p;
}
