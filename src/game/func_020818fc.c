/* Converted from lsw2-cpp (func_020818fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020818fc(ds_ptr arg0_va) {
    s32 i;
    s32 v;
    ds_ptr p;

    for (i = 0; i < 5; i++) {
        v = DS_FIELD_R(s32, arg0_va, 0x134 + (u32) i * 4);
        if (v != 0) {
            func_0205e860(v);
        }
        DS_FIELD_W(s32, arg0_va, 0x134 + (u32) i * 4, 0);
    }
    v = DS_FIELD_R(s32, arg0_va, 0x15C);
    if (v != 0) {
        func_0205e860(v);
    }
    DS_FIELD_W(s32, arg0_va, 0x15C, 0);
    p = game_camera_get();
    DS_FIELD_W(s8, p, 0x1B0, 0);
    DS_FIELD_W(s32, p, 0x1AC, (s32) (DS_FIELD_R(s32, p, 0x1AC) | 4));
    G3X_SetClearColor(0, 0x1F, 0x7FFF, 0x3F, 0);
    func_0200171c(0);
}
