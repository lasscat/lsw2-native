/* Converted from lsw2-cpp (func_0201aca8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0201aca8(ds_ptr arg0) {
    u32 temp_r0;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fd0f0));
    func_0201b48c(arg0);
    func_02060e6c(arg0);
    temp_r0 = (u32) (DS_FIELD_R(s32, arg0, 0x10) << 0x16) >> 0x1E;
    if ((temp_r0 != 1) && (temp_r0 != 3)) {

    } else {
        func_0201a8bc(arg0);
    }
    func_02001900(arg0);
    func_0205e84c(arg0);
    return arg0;
}
