/* Converted from lsw2-cpp (func_020ae4d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ae4d4(void) {
    s32 temp_r0;

    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x14);
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x30, 0);
    func_020ad7a4(3);
    temp_r0 = WM_EndMP(DS_ADDR(func_020ae578));
    if (temp_r0 == 0) {
        return func_020ae5a0();
    }
    if (temp_r0 != 2) {
        func_020ad528(DS_ADDR(data_02100184));
        func_020ad8b4(temp_r0);
        return 0;
    }
    func_020addf0(0x15);
    if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x30) == 0) {
        func_020ad528(DS_ADDR(data_0210019c));
        return func_020ae5a0();
    }
    func_020ad528(DS_ADDR(data_02100104));
    return 0;
}
