/* Converted from lsw2-cpp (func_0205bfc8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205bfc8(ds_ptr arg0, s32 arg1) {
    DS_FIELD_W(s32, arg0, 0x14, func_01ffa41c(arg1));
    DS_FIELD_W(s32, arg0, 0x18, func_01ffa41c(arg1));
    DS_FIELD_W(s32, arg0, 0x10, func_01ffa41c(arg1));
    func_01ffa430(arg0, arg1);
}
