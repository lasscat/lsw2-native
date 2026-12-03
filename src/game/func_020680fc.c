/* Converted from lsw2-cpp (func_020680fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020680fc(ds_ptr arg0) {
    s32 temp_r1;

    if (DS_FIELD_R(u8, arg0, 1) == 0) {
        return;
    }
    temp_r1 = DS_FIELD_R(s32, arg0, 4);
    if (temp_r1 != 0) {
        DS_FIELD_W(s32, arg0, 4, (s32) (temp_r1 - 1));
        return;
    }
    func_0206818c(arg0);
    func_02068154(arg0);
}
