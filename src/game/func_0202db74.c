/* Converted from lsw2-cpp (func_0202db74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202db74(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr temp_r1 = DS_FIELD_R(ds_ptr, arg1, 0x5FC);
    if (temp_r1 == 0u) {
        DS_FIELD_W(s32, arg0, 0, 0xA000);
        return;
    }
    func_0202cbd4(arg0, temp_r1);
}
