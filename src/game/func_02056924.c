/* Converted from lsw2-cpp (func_02056924) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02056924(s32 arg0, ds_ptr arg1) {
    void *temp_r0;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == NULL) {
        return;
    }
    if (DS_FIELD_R(u8, arg1, 2) != DS_FIELD_R(u16, temp_r0, 0x182)) {
        return;
    }
    func_020675d8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                  DS_FIELD_R(u8, arg1, 3));
}
