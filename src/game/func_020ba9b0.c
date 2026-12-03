/* Converted from lsw2-cpp (func_020ba9b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ba9b0(ds_ptr arg0) {
    s8 temp_r1;

    temp_r1 = DS_FIELD_R(s8, arg0, 6);
    if (temp_r1 != -1) {
        DS_FIELD_W(s8, arg0, 6, (s8) (temp_r1 - 1));
        if (DS_FIELD_R(s8, arg0, 6) != 0) {
            return;
        }
    }
    func_0205e5b0(DS_FIELD_R(s32, arg0, 0));
    DS_FIELD_W(s32, arg0, 0, 0);
}
