/* Converted from lsw2-cpp (func_0202cb7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_0202cb7c(ds_ptr arg0) {
    void *temp_r0;

    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x24);
    if (temp_r0 != NULL) {
        return DS_FIELD_R(u8, temp_r0, 2);
    }
    return 0U;
}
