/* Converted from lsw2-cpp (func_0205509c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205509c(void) {
    if (DS_GLOBAL(u16, data_02101d78) == 0) {
        game_error_show_message(0);
    }
    return 1;
}
