/* Converted from lsw2-cpp (func_02060e38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02060e38(ds_ptr arg0) {
    const s32 value = DS_FIELD_R(s32, arg0, 0x48);
    if (value == 0) {
        return;
    }
    func_02060d3c(arg0, value);
}
