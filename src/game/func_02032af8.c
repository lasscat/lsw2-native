/* Converted from lsw2-cpp (func_02032af8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02032af8(s32 arg0) {
    u16 temp_r1;

    temp_r1 = DS_FIELD_R(u16, arg0, 0x16);
    if (temp_r1 == 0xf5) {
        return;
    }
    DS_VCALL(DS_FIELD_R(ds_ptr, arg0, 4), 0x24, s32(*)(ds_ptr, s32, s32, s32, s32), DS_FIELD_R(ds_ptr, arg0, 4), temp_r1, 1, 1, 0);
}
