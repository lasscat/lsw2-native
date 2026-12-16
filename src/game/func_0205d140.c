/* Converted from lsw2-cpp (func_0205d140) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u16 game_input_get_held(s32 arg0, s32 arg1) {
    if (arg1 == 4) {
        arg1 = DS_FIELD_R(u8, arg0, 0x2A);
    }
    return DS_FIELD_R(u16, arg0, (u32) arg1 * 10u);
}
