/* Converted from lsw2-cpp (func_0201c814) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0201c814(ds_ptr arg0_va) {
    u16 *arg0 = (arg0_va != 0u) ? DS_PTR(u16, arg0_va) : NULL;
    if (!(*arg0 & 0xF)) {
        return 1;
    }
    return 0;
}
