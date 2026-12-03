/* Converted from lsw2-cpp (func_020b5ba8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b5ba8(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_r4;

    if (DS_FIELD_R(ds_ptr, DS_ADDR(data_0210daf0), 4) == NULL) {
        return;
    }
    temp_r4 = DS_FIELD_R(s32, DS_ADDR(data_0210daf0), 0);
    DS_FIELD_R(ds_ptr, DS_ADDR(data_0210daf0), 4)(arg0, arg1, arg2);
    DS_FIELD_W(s32, DS_ADDR(data_0210daf0), 0, temp_r4);
}
