/* Converted from lsw2-cpp (func_020966c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020966c4(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0x38) != 0) {
        func_020966e8(arg0);
    }
    DS_FIELD_W(u8, arg0, 0x38, 1U);
}
