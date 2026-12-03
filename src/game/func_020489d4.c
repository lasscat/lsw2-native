/* Converted from lsw2-cpp (func_020489d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020489d4(ds_ptr arg0) {
    s32 temp_r5;

    temp_r5 = DS_FIELD_R(s32, arg0, 0x34);
    if ((temp_r5 != 0) && (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 4), 8) & 0x802)) {
        if (temp_r5 != 0) {
            func_0204a0c4(temp_r5);
            func_0205e84c(temp_r5);
        }
        DS_FIELD_W(s32, arg0, 0x34, 0);
    }
    func_0202fa64(arg0);
    if (!(DS_GLOBAL(s32, data_02104d90) & 1)) {
        func_02048ac8(arg0);
        return;
    }
    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, arg0, 4), 0x64, 0);
}
