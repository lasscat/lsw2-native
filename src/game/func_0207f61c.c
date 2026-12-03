/* Converted from lsw2-cpp (func_0207f61c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0207f61c(ds_ptr arg0) {
    void *temp_r0;

    temp_r0 = func_02067080(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), DS_FIELD_R(s32, arg0, 4),
                            DS_FIELD_R(s32, arg0, 8));
    if ((temp_r0 != NULL) && ((s32) DS_FIELD_R(s16, temp_r0, 0x6B6) <= (s32) DS_FIELD_R(u16, arg0, 0xC))) {
        func_020675d8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                      DS_FIELD_R(u16, arg0, 0xE));
        return 1;
    }
    return 0;
}
