/* Converted from lsw2-cpp (func_020ae170) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ae170(void) {
    s32 err;

    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x28);
    if ((u32) (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x20) - 4) <= 2U) {
        return 1;
    }
    err = WM_StartParent(DS_ADDR(func_020ae1d0));
    if (err != 2) {
        func_020ad8b4(err);
        return 0;
    }
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 8, 0);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0xE, 1);
    return 1;
}
