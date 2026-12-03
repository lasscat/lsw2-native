/* Converted from lsw2-cpp (func_02047d54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02047d54(ds_ptr arg0, s32 arg1, s32 arg2) {
    s8 var_ip;

    var_ip                         = 0;
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe384));
    if (arg2 != 0) {
        var_ip = 0xF;
    }
    DS_FIELD_W(s8, arg0, 0xE, var_ip);
}
