/* Converted from lsw2-cpp (func_020ae0d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ae0d8(void) {
    s32 temp_r0;

    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x20);
    func_020ad7a4(3);
    temp_r0 = WM_SetParentParameter(DS_ADDR(func_020ae128), DS_ADDR(data_0210b3a0));
    if (temp_r0 == 2) {
        return 1;
    }
    func_020ad8b4(temp_r0);
    func_020ad7a4(9);
    return 0;
}
