/* Converted from lsw2-cpp (func_02016634) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02016634(s32 arg0) {
    u8 temp_r1;

    temp_r1 = DS_FIELD_R(u8, arg0, 0x1D9);
    if (temp_r1 == 0) {
        return;
    }
    func_020675d8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                  (s32) temp_r1);
}
