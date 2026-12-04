/* Converted from lsw2-cpp (func_020ae010) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ae010(void) {
    s32 temp_r0;

    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x1C);
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x30, 0);
    temp_r0                                = WM_Reset(DS_ADDR(func_020ae094));
    if (temp_r0 != 2) {
        func_020af0b4(temp_r0);
        func_020ad528(DS_ADDR(data_021000e8));
        func_020ad8b4(temp_r0);
        return 0;
    }
    func_020addf0(0x1D);
    if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x30) == 0) {
        return 1;
    }
    func_020ad528(DS_ADDR(data_02100104));
    return 0;
}
