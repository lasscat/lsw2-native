/* Converted from lsw2-cpp (func_02083340) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_02083340(ds_ptr arg0, s32 arg1) {
    if (arg1 == -1) {
        return 0x26U;
    }
    return *(s8 *) (DS_FIELD_R(s32, arg0, 0x15C) + arg1);
}
