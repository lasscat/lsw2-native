/* Converted from lsw2-cpp (func_02043148) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02043148(ds_ptr arg0) {
    if ((arg0 != NULL) && (*((u8 *) (DS_ADDR(data_020f6bab) + (DS_FIELD_R(u8, arg0, 0x6C3) * 0x24))) == 0)) {
        return 1;
    }
    return 0;
}
