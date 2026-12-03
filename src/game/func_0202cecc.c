/* Converted from lsw2-cpp (func_0202cecc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0202cecc(ds_ptr arg0, ds_ptr arg1) {
    s32 temp_r0;
    s32 temp_r1;

    temp_r1 = DS_FIELD_R(s32, arg1, 4);
    temp_r0 = DS_FIELD_R(s32, arg0, 4);
    if (temp_r0 < temp_r1) {
        return -1;
    }
    if (temp_r0 > temp_r1) {
        return 1;
    }
    return 0;
}
