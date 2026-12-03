/* Converted from lsw2-cpp (func_02060e50) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02060e50(ds_ptr arg0) {
    if ((DS_FIELD_R(s32, arg0, 8) & 0x80000) != 0x80000) {
        return;
    }
    func_02060e6c(arg0);
}
