/* Converted from lsw2-cpp (func_020add78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020add78(void) {
    s32 temp_r0;
    s32 var_r0;

    func_020ad528(DS_ADDR(data_02100094));
    func_020ad7a4(3);
    temp_r0 = WM_End(DS_ADDR(func_020aeea8));
    if (temp_r0 == 0) {
        return 1;
    }
    if (temp_r0 == 2) {
        func_020addf0(9);
        if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x30) == 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    return 0;
}
