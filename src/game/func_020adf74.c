/* Converted from lsw2-cpp (func_020adf74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020adf74(void) {
    s32 temp_r0;

    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x31);
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x30, 0);
    temp_r0                                = WM_PowerOn(DS_ADDR(func_020adfdc));
    if (temp_r0 == 0) {
        return 1;
    }
    if (temp_r0 != 2) {
        func_020ad8b4(temp_r0);
        return 0;
    }
    func_020addf0(0x32);
    if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x30) == 0) {
        return 1;
    }
    return 0;
}
