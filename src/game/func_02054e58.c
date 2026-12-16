/* Converted from lsw2-cpp (func_02054e58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02054e58(s32 arg0) {
    if (!(DS_GLOBAL(s32, data_027e02a8) & 0x800)) {
        return;
    }
    game_error_show_message(arg0);
}
