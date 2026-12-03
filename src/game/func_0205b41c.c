/* Converted from lsw2-cpp (func_0205b41c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205b41c(s32 arg0, s16 arg1, s32 arg2) {
    void *sp4;
    s16 sp0;

    sp0 = arg1;
    func_0205af6c(&sp4, arg0, &sp0);
    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, sp4, 0x10), 4, arg2);
}
