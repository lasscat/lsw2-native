/* Converted from lsw2-cpp (func_020adc88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020adc88(ds_ptr self, s32 enabled) {
    (void) self;
    if (WM_SetEntry(0, enabled) == 2) {
        return 1;
    }
    return 0;
}
