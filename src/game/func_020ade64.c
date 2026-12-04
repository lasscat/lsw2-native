/* Converted from lsw2-cpp (func_020ade64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Returns 0 on failure and 1 on success. */
ds_ptr func_020ade64(void) {
    s32 temp_r0;

    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x2e);
    temp_r0 = WM_Init(DS_ADDR(data_0210cb80), 2);
    if (temp_r0 != 0) {
        func_020ad8b4(temp_r0);
        return 0u;
    }
    func_020ad7a4(3);
    if (func_020adec8() == 0) {
        return 0u;
    }
    if (func_020adf74() == 0) {
        return 0u;
    }
    return 1u;
}
