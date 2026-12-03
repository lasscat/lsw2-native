/* Converted from lsw2-cpp (func_020aedc8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020aedc8(void) {
    s32 temp_r0;

    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0xA);
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x30, 0);
    temp_r0                                = WM_Disconnect(DS_ADDR(func_020aee68), 0);
    if (temp_r0 == 0) {
        return 1;
    }
    if (temp_r0 != 2) {
        if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x20) == 8) {
            func_020ad528(DS_ADDR(data_021003b8));
            return 1;
        }
        func_020ad8b4(temp_r0);
        return 0;
    }
    func_020ad528(DS_ADDR(data_021003d0));
    func_020ad7a4(3);
    func_020addf0(0xB);
    if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x30) == 0) {
        return 1;
    }
    return 0;
}
