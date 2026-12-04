/* Converted from lsw2-cpp (func_020aeb40) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020aeb40(void) {
    s32 temp_r0;

    temp_r0 = func_020d78c0(DS_ADDR(func_020aeba4), DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x38), (u16) DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x40),
                      DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x24), (s32) (u16) DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x3C), 1);
    if (temp_r0 == 2) {
        return 1;
    }
    func_020ad8b4(temp_r0);
    return 0;
}
