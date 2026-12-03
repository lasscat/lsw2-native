/* Converted from lsw2-cpp (func_0205eb98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205eb98(ds_ptr arg0) {
    void **temp_r0;

    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x24);
    if (temp_r0 != NULL) {
        if (temp_r0 != NULL) {
            DS_FIELD_R(ds_ptr, *temp_r0, 4)(temp_r0);
        }
        DS_FIELD_W(ds_ptr, arg0, 0x24, NULL);
    }
    DS_FIELD_W(s32, arg0, 0x20, (s32) (DS_FIELD_R(s32, arg0, 0x20) & ~2));
}
