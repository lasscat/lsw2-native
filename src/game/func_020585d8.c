/* Converted from lsw2-cpp (func_020585d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020585d8(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    s32 var_r5;
    s32 var_r0;

    func_02058a48(arg1[0], arg1[2], arg1[3], arg1[4], arg1[5], arg1[6], arg1[1]);
    var_r5 = game_save_get_byte_flag(DS_ADDR(data_02104d90), arg1[0]);
    var_r0 = game_save_get_byte_flag(DS_ADDR(data_02104d90), arg1[2]);
    func_02058454(arg0, var_r5, arg1[1], var_r0, arg1[3], arg1[4], arg1[5], arg1[6]);
}
