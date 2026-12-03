/* Converted from lsw2-cpp (func_0206cf14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0206cf14(ds_ptr arg0, s32 arg1) {
    s32 var_r4;

    var_r4                       = 0;
    DS_FIELD_W(s32, arg0, 0x78, (s32) (DS_FIELD_R(s32, arg0, 0x78) - arg1));
    DS_FIELD_W(s32, arg0, 0x7C, (s32) (DS_FIELD_R(s32, arg0, 0x7C) + arg1));
    if ((s32) (DS_FIELD_R(s32, arg0, 0x7C) - DS_FIELD_R(s32, arg0, 0x78)) > (s32) (DS_FIELD_R(s32, arg0, 0x70) + 8)) {
        var_r4 = 1;
    }
    if ((s32) DS_FIELD_R(s32, arg0, 0x7C) >= 0xFF) {
        DS_FIELD_W(s32, arg0, 0x78, 0);
        DS_FIELD_W(s32, arg0, 0x7C, 0xFF);
        var_r4                       = 1;
    }
    func_02067ca0(arg0 + 0x4C, (u8) DS_FIELD_R(s32, arg0, 0x78), 0, (u8) DS_FIELD_R(s32, arg0, 0x7C), 0xFF);
    return var_r4;
}
