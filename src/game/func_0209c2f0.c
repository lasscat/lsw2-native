/* Converted from lsw2-cpp (func_0209c2f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209c2f0(s32 arg0, ds_ptr arg1_va, s32 arg2, s32 arg3, s32 arg4) {
    s32 *arg1 = (arg1_va != 0u) ? DS_PTR(s32, arg1_va) : NULL;
    func_020661b4(arg0 + 0x34, arg2);
    if (arg2 > 0) {
        func_0206574c(arg0 + 0x34, 3, -1);
    } else if (arg2 == 0) {
        func_0206574c(arg0 + 0x34, 0, -1);
    } else {
        func_0206574c(arg0 + 0x34, 9, -1);
    }
    *arg1 = func_02065be8(arg0 + 0x34, *arg1, arg3, arg4, game_text_decode_string(0x292), 1);
}
