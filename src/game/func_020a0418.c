/* Converted from lsw2-cpp (func_020a0418) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020a0418(ds_ptr arg0, s32 arg1, s8 arg2) {
    DS_FIELD_W(s32, arg0, 0x21C, arg1);
    DS_FIELD_W(s8, arg0, 0x23D, arg2);
    func_020a99a8(arg0);
}
