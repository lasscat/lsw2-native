/* Converted from lsw2-cpp (func_0200e890) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200e890(ds_ptr arg0, s32 arg1) {
    s32 temp_r4;

    func_02075c14(arg0 + 0x6F8, arg0, arg1);
    if ((DS_FIELD_R(s32, arg0, 8) & 1) != 1) {
        return;
    }
    temp_r4 = func_0200ea7c(arg0);
    if (func_0204a880(arg0 + 0x5CE) == 0) {
        DS_FIELD_W(s32, arg0, 0x6AC, temp_r4);
        return;
    }
    func_0200e8f0(arg0, temp_r4);
}
