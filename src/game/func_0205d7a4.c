/* Converted from lsw2-cpp (func_0205d7a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205d7a4(s32 arg0) {
    u16 temp_r3;

    temp_r3 = DS_FIELD_R(u16, arg0, 0xC);
    if (temp_r3 != 0) {
        func_0205e084(DS_FIELD_R(s32, arg0, 0x10), DS_FIELD_R(s32, arg0, 4), DS_FIELD_R(s32, arg0, 8), (s32) temp_r3);
    }
    func_0205df94(DS_FIELD_R(s32, arg0, 0x10));
    func_0205d568(arg0);
}
