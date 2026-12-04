/* Converted from lsw2-cpp (func_0209f948) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x74];
    ds_ptr f74;
    u8 pad1[0x28];
    ds_ptr fa0;
    u8 pad2[0x0d];
    u8 fb1;
} Obj;

void func_0209f948(ds_ptr o_va, s32 val, ...) {
    ds_ptr f74;
    ds_ptr fa0;
    s32 t;
    u16 v;
    u32 lim;

    f74 = DS_FIELD_R(ds_ptr, o_va, 0x74);
    DS_FIELD_W(s32, f74, 0x0, val);
    fa0 = DS_FIELD_R(ds_ptr, o_va, 0xa0);
    if (fa0 == 0) {
        return;
    }
    DS_FIELD_W(u8, o_va, 0xb1, 0);
    t   = DS_FIELD_R(s32, f74, 0x0);
    v   = DS_FIELD_R(u16, fa0, 0x0);
    lim = (u32) (t >> 12);
    if (v >= lim) {
        return;
    }
    for (;;) {
        u8 idx = (u8) (DS_FIELD_R(u8, o_va, 0xb1) + 1);
        DS_FIELD_W(u8, o_va, 0xb1, idx);
        v = DS_FIELD_R(u16, fa0, (u32) (idx * 6));
        if (lim <= v) {
            break;
        }
    }
}
