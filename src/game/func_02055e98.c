/* Converted from lsw2-cpp (func_02055e98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02055e98(s32 arg0, s32 arg1, s32 arg2) {
    s32 (*temp_r3)(s32, s32);

    temp_r3 = *((s32 *) (DS_ADDR(data_020ed928) + (arg0 * 4)));
    if (temp_r3 == NULL) {
        return;
    }
    temp_r3(arg1, arg2);
}
