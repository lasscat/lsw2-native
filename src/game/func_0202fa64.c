/* Converted from lsw2-cpp (func_0202fa64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202fa64(ds_ptr arg0) {
    void *temp_r0;

    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x2c);
    if (temp_r0 != NULL) {
        if (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 4), 8) & 0x802) {
            func_020b973c(temp_r0);
            DS_FIELD_W(ds_ptr, arg0, 0x2c, NULL);
        } else {
            DS_FIELD_R(u8, temp_r0, 0x1a) |= 1;
        }
    }
}
