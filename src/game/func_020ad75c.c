/* Converted from lsw2-cpp (func_020ad75c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ad75c(void) {
    s32 temp_r0;

    func_020ad528(DS_ADDR(data_020fff80));
    temp_r0                                = func_020d7d48(DS_ADDR(data_0210b720));
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x30, temp_r0);
    if (temp_r0 == 0) {
        return 1;
    }
    func_020ad528(DS_ADDR(data_020fff94));
    return 0;
}
