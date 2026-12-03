/* Converted from lsw2-cpp (func_020ba86c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_020ba86c(s32 a0) {
    u8 buf[0x24];

    if (a0 == 0xffff) {
        return 0;
    }
    func_020ba778(DS_FIELD_R(s32, DS_ADDR(data_0210db84), 0x7c) + a0 * 0x24, 0);
    func_020ba798(buf, 0x24);
    return (buf[5] & 0x10) ? 1 : 0;
}
