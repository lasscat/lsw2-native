/* Converted from lsw2-cpp (func_020adaf0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020adaf0(void) {
    s32 temp_r0;

    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 2, 0);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0xC, 0x65);
    func_020ad7a4(3);
    temp_r0 = func_020aeed0(1);
    if (temp_r0 == 0x18) {
        func_020ad8b4(0x18);
        func_020ad7a4(9);
        return 0;
    }
    if (temp_r0 == 2) {
        return 1;
    }
    func_020ad8b4(temp_r0);
    func_020ad7a4(9);
    return 0;
}
