/* Converted from lsw2-cpp (func_0209a3cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209a3cc(s32 arg0) {
    s32 temp_r1;

    temp_r1 = DS_FIELD_R(s32, arg0, 0xE8);
    if (temp_r1 == 0) {
        func_0209b0b8(arg0);
    } else if (temp_r1 == 1) {
        func_0209af38(arg0);
    }
    func_0209aaa4(arg0);
    func_02072f94();
    func_0209a40c(arg0);
}
