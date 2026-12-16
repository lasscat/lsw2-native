/* Converted from lsw2-cpp (func_0207dba4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0207dba4(void) {
    if ((game_input_is_any_just_pressed(DS_ADDR(data_021027f8), 1) != 0) ||
        (!(DS_GLOBAL(s32, data_027e02a8) & 0x40) && (((u32) (DS_GLOBAL(u8, data_021044a4) << 0x1B) >> 0x1F) != 0))) {
        return 1;
    }
    return 0;
}
