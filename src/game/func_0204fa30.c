/* Converted from lsw2-cpp (func_0204fa30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u16 func_0204fa30(ds_ptr arg0) {
    void *temp_r0;

    if ((DS_FIELD_R(u8, arg0, 0) != 0) && (DS_FIELD_R(u8, arg0, 1) == 0)) {
        temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x10);
        if (temp_r0 != NULL) {
            return DS_FIELD_R(u16, temp_r0, 2);
        }
    }
    return 6U;
}
