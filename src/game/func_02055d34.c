/* Converted from lsw2-cpp (func_02055d34) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02055d34(s32 arg0, s32 arg1, s32 arg2, ds_ptr arg3) {
    func_02055d0c(arg0, arg3 + (arg1 * 2), DS_FIELD_R(s32, arg3, 0x200) + (arg1 * 2), arg2 * 2);
}
