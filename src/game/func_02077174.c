/* Converted from lsw2-cpp (func_02077174) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s8 func_02077174(ds_ptr arg0) {
    u8 temp_r1_2;
    temp_r1_2 = DS_FIELD_R(u8, arg0, 0xD0);
    if (temp_r1_2 == 1) {
        return DS_FIELD_R(s8, (arg0 + DS_FIELD_R(s8, arg0, 0xD2)), 0x137);
    }
    if (temp_r1_2 == 0) {
        return DS_FIELD_R(s8, (arg0 + DS_FIELD_R(s8, arg0, 0xD2)), 0x130);
    }
    return DS_FIELD_R(s8, (arg0 + DS_FIELD_R(s8, arg0, 0xD2)), 0x13E);
}
