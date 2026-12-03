/* Converted from lsw2-cpp (func_020ba0a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ba0a4(void) {
    u32 var_r4;

    var_r4 = (u32) DS_FIELD_R(u32, DS_ADDR(data_0210dc20), 0x52C) >> 1;
    if (DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x498) & 4) {
        var_r4 = var_r4 >> 1;
    }
    func_020ba4b8(DS_ADDR(data_0210e0bc), DS_ADDR(data_0210e0e8), var_r4);
    func_020ba4b8(DS_ADDR(data_0210e0bc), DS_ADDR(data_0210e118), var_r4);
    DC_FlushRange(DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x528), 0x2000);
}
