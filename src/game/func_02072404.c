/* Converted from lsw2-cpp (func_02072404) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02072404(ds_ptr arg0, s32 arg1) {
    DS_FIELD_W(s32, arg0, 0xA4, arg1);
    if (arg1 != 3) {
        return;
    }
    func_02053c2c(arg0 + 0x28, 0, 4, 0x20, 0xD, 0);
}
