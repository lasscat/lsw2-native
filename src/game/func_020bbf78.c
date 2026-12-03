/* Converted from lsw2-cpp (func_020bbf78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bbf78(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp;

    temp = DS_FIELD_R(ds_ptr, arg0, 0x64);
    if (temp != NULL) {
        DS_FIELD_W(s32, temp, 0x10, DS_FIELD_R(s32, temp, 0x10) - 1);
        if ((DS_FIELD_R(s32, temp, 0xC) == 0) && (DS_FIELD_R(s32, temp, 0x10) == 0)) {
            func_020c099c(temp);
        }
    }
    temp                           = func_020c0fd0(DS_ADDR(data_0211179c), arg1, arg2, arg3);
    DS_FIELD_W(ds_ptr, arg0, 0x64, temp);
    DS_FIELD_W(s32, temp, 0x10, DS_FIELD_R(s32, temp, 0x10) + 1);
}
