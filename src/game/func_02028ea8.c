/* Converted from lsw2-cpp (func_02028ea8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02028ea8(ds_ptr arg0, s32 arg1, s32 arg2) {
    void *temp_r2;

    if ((arg1 != 0) && (arg2 != 0)) {
        if (func_02028534(DS_FIELD_R(s32, arg0, 0x10)) != 0) {
            return;
        }
        func_02028398(DS_FIELD_R(s32, arg0, 0x10), arg1, arg2);
        temp_r2 = DS_FIELD_R(ds_ptr, arg0, 0x14);
        if (temp_r2 == NULL) {
            return;
        }
        DS_FIELD_W(s32, temp_r2, 8, (s32) (DS_FIELD_R(s32, temp_r2, 8) | 2));
        DS_FIELD_W(ds_ptr, arg0, 0x14, NULL);
    }
}
