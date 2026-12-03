/* Converted from lsw2-cpp (func_0205b3cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205b3cc(s32 arg0, s32 arg1) {
    s32 sp8;
    s32 sp4;
    volatile s32 sp0;
    func_0205af6c(&sp8, arg0, arg1);
    if (sp8 == (arg0 + 4)) {
        return 0;
    }
    sp0 = sp8;
    func_0205b488(&sp4, arg0, sp8);
    return 1;
}
