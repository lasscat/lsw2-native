/* Converted from lsw2-cpp (func_0205d140) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u16 func_0205d140(s32 arg0, s32 arg1) {
    if (arg1 == 4) {
        arg1 = *(u8 *) (arg0 + 0x2A);
    }
    return *(u16 *) (arg0 + arg1 * 10);
}
