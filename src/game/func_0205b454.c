/* Converted from lsw2-cpp (func_0205b454) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205b454(s32 arg0, s16 arg1) {
    void *sp4;
    s16 sp0;

    sp0 = arg1;
    func_0205af6c(&sp4, arg0, &sp0);
    return DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, sp4, 0x10), 4);
}
