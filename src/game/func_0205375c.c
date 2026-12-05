/* Converted from lsw2-cpp (func_0205375c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205375c(s32 arg0, ds_ptr arg1) {
    ds_ptr t;

    t                         = func_020531d8(arg0);
    DS_FIELD_W(s32, t, 0x10, (s32) DS_FIELD_R(s32, arg1, 0));
    DS_FIELD_W(s32, t, 0x14, (s32) DS_FIELD_R(s32, arg1, 4));
    if ((DS_FIELD_R(s32, arg1, 0) == 0) && (DS_FIELD_R(s32, arg1, 4) == 0)) {
        t                               = func_020531d8(arg0);
        DS_FIELD_W(s32, t, 4, (s32) (DS_FIELD_R(s32, t, 4) & ~4));
    } else {
        t                               = func_020531d8(arg0);
        DS_FIELD_W(s32, t, 4, (s32) (DS_FIELD_R(s32, t, 4) | 4));
    }
    if ((func_020539c8(arg0) != 0) || (func_02053964(arg0) != 0)) {
        t                      = func_020531d8(arg0);
        DS_FIELD_W(s32, t, 4, (s32) (DS_FIELD_R(s32, t, 4) | 1));
    } else {
        t                      = func_020531d8(arg0);
        DS_FIELD_W(s32, t, 4, (s32) (DS_FIELD_R(s32, t, 4) | 2));
    }
}
