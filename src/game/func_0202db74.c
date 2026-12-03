/* Converted from lsw2-cpp (func_0202db74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202db74(ds_ptr arg0, ds_ptr arg1) {
    if (DS_FIELD_R(s32, arg1, 0x5FC) == 0) {
        *arg0 = 0xA000;
        return;
    }
    func_0202cbd4();
}
