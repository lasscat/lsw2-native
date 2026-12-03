/* Converted from lsw2-cpp (func_02018010) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02018010(ds_ptr arg0, u16 arg1, u16 arg2) {
    u16 buf[2];
    s32 diff;

    func_0201811c(&buf[1], arg0, arg1, 0);
    buf[0] = DS_FIELD_R(u16, arg0, 0xca);
    diff   = (s16) (u16) (buf[1] - buf[0]);
    if (diff < 0) {
        diff = -diff;
    }
    return *(volatile u16 *) &arg2 > (u16) diff;
}
