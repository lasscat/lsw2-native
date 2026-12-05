/* Converted from lsw2-cpp (func_020b3fd0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b3fd0(s32 arg0) {
    ds_ptr temp_r1 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dafc), (u32)arg0 * 4);

    if (temp_r1 == 0) {
        return;
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = temp_r1;
    if (DS_FIELD_R(u8, temp_r1, 0x25) != 1) {
        return;
    }
    func_020b8724();
    {
        ds_ptr obj = DS_GLOBAL(ds_ptr, data_0210daf0);
        DS_FIELD_W(u8, obj, 0x25, 2);
    }
}
