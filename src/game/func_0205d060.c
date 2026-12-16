/* Converted from lsw2-cpp (func_0205d060) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 game_input_is_held(s32 arg0, s32 arg1, s32 arg2) {
    u32 flags;

    if (arg2 == 4) {
        arg2 = DS_FIELD_R(u8, (ds_ptr)arg0, 0x2A);
    }
    flags = DS_FIELD_R(u16, (ds_ptr)arg0, (u32)arg2 * 10u);
    return (flags & (u16) arg1) != 0;
}
