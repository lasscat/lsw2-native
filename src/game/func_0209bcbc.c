/* Converted from lsw2-cpp (func_0209bcbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209bcbc(s32 arg0, s32 arg1) {
    s16 *p;

    if (*(u8 *) (arg0 + 0x50) == 0) {
        return;
    }
    p  = (s16 *) (arg0 + 0x24) + arg1;
    *p = *p + 1;
}
