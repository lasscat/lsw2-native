/* Converted from lsw2-cpp (func_02090d58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02090d58(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0x924u) == 0u) {
        return;
    }
    func_02090d7c(arg0);
    DS_FIELD_W(u8, arg0, 0x924u, 0u);
}
