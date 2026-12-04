/* Converted from lsw2-cpp (func_02046990) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02046990(ds_ptr arg0) {
    if ((((u32) (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0x14E) << 0x1E) >> 0x1F) == 1) &&
        (DS_FIELD_R(u8, DS_ADDR(data_020ed2f5), DS_FIELD_R(u8, arg0, 0x16) * 0x10) == 0x1F)) {
        return 1;
    }
    return 0;
}
