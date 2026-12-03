/* Converted from lsw2-cpp (func_020aee68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020aee68(s32 arg0) {
    u16 temp_r0;

    temp_r0 = DS_FIELD_R(u16, arg0, 2);
    if ((temp_r0 != 0) && (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x20) != 8)) {
        func_020ad8b4((s32) temp_r0);
        return;
    }
    func_020ad7a4(1);
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0xB);
}
