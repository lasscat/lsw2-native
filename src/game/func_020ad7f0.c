/* Converted from lsw2-cpp (func_020ad7f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ad7f0(s32 arg0, s32 arg1) {
    s32 temp_r0;

    DC_FlushRange(arg1, DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x3C));
    temp_r0 = WM_StepDataSharing(DS_ADDR(data_0210b720), arg1, DS_ADDR(data_0210b520));
    if (temp_r0 == 3) {
        func_020ad8b4(temp_r0);
        return 0;
    }
    if (temp_r0 == 7) {
        return 1;
    }
    if (temp_r0 == 5) {
        func_020ad528(DS_ADDR(data_020fffbc));
        func_020ad8b4(temp_r0);
        return 0;
    }
    if (temp_r0 == 0) {
        return 1;
    }
    func_020ad8b4(temp_r0);
    return 0;
}
