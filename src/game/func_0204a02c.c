/* Converted from lsw2-cpp (func_0204a02c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0204a02c(ds_ptr arg0, ds_ptr arg1, s32 arg2) {
    s32 var_r0;
    ds_ptr var_r2;

    DS_FIELD_W(s32, arg0, 0, arg2);
    DS_FIELD_W(s32, arg0, 4, 0);
    var_r2                    = arg0 + 8;
    do {
        DS_FIELD_W(s32, var_r2, 4, 0);
        var_r2 += 0xC;
    } while ((u32) var_r2 < (u32) (arg0 + 0x68));
    DS_FIELD_W(s8, arg0, 0x68, 0);
    func_0205e624(arg0 + 8, 0, 0x60);
    if (DS_FIELD_R(u8, arg1, 0x5DA) != DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A)) {
        var_r0 = 0;
    } else {
        var_r0 = func_020aa8f0(game_camera_get(), arg2 + 0xB0, 1, 0, 0xFF, 0);
    }
    DS_FIELD_W(s32, arg0, 4, var_r0);
    return arg0;
}
