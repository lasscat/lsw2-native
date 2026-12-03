/* Converted from lsw2-cpp (func_02060290) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02060290(ds_ptr p, s32 v, ...) {
    s32 val                   = *(volatile s32 *) &v;
    DS_FIELD_W(s32, p, 0x1c, val);
    func_02060710(p);
}
