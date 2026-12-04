/* Converted from lsw2-cpp (func_020adec8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020adec8(void) {
    s32 temp_r0;

    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x2F);
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x30, 0);
    temp_r0                                = WM_Enable(DS_ADDR(func_020adf4c));
    if (temp_r0 == 0) {
        func_020ad528(DS_ADDR(data_0210009c));
        return 1;
    }
    if (temp_r0 != 2) {
        func_020ad8b4(temp_r0);
        return 0;
    }
    func_020ad528(DS_ADDR(data_021000b4));
    func_020addf0(0x30);
    if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x30) == 0) {
        return 1;
    }
    return 0;
}
