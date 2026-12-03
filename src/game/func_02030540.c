/* Converted from lsw2-cpp (func_02030540) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

void func_02030540(ds_ptr arg0, u32 arg1, u16 arg2) {
    s32 lim;
    s32 res;

    DS_FIELD_R(s32, DS_FIELD_R(s32, arg0, 4), 8) &= ~0x200;
    lim = (s32) ((((s64) DS_FIELD_R(s32, arg0, 0x14) * (s64) DS_ADDR(data_02101b70)[0]) + 0x800) >> 12);

    if (arg1 != 0) {
        volatile s32 t;
        s32 v;
        func_02007f24(&t, 0.1);
        v                            = DS_FIELD_R(s32, arg0, 0x10) + t;
        DS_FIELD_W(s32, arg0, 0x10, v);
        if (v > lim) {
            DS_FIELD_W(s32, arg0, 0x10, lim);
        }
    } else {
        volatile s32 t;
        s32 v;
        func_02007f24(&t, 0.1);
        v                            = DS_FIELD_R(s32, arg0, 0x10) - t;
        DS_FIELD_W(s32, arg0, 0x10, v);
        if (v < 0) {
            DS_FIELD_W(s32, arg0, 0x10, 0);
        }
    }

    if (DS_FIELD_R(u8, arg0, 0x1d) != 0) {
        HalfWord h;
        h.v = 0x71c;
        res = func_02031214(arg0, arg2, h);
    } else {
        HalfWord h;
        h.v = 0x71c;
        res = func_02018210((void *) DS_FIELD_R(s32, arg0, 4), arg2, h);
    }
    func_0203095c(arg0, arg1, res);
}
