/* Converted from lsw2-cpp (func_02064b3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02064b3c(ds_ptr arg0, ds_ptr arg1_va, ds_ptr arg2, s32 arg3, s32 arg4) {
    s16 *arg1 = (arg1_va != 0u) ? DS_PTR(s16, arg1_va) : NULL;
    s16 buf[2];
    s16 h;
    u8 *p;

    p      = (u8 *) func_02066708(arg3);
    h      = func_020658c8(arg2, p);
    buf[0] = func_02065840(arg2, p);
    buf[1] = h;
    if (arg4 == 1) {
        arg1[0] = (s16) (arg1[0] - (buf[0] + 1) / 2);
    } else if (arg4 == 2) {
        arg1[0] = (s16) (arg1[0] - buf[0]);
    }
    func_02064b10(arg0, arg1, buf);
}
