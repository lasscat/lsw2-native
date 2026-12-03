/* Converted from lsw2-cpp (func_020bb918) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020bb918(u32 arg0) {
    u16 idx;
    ds_ptr p;

    if (arg0 != 0xFFFFFFFFU) {
        idx = arg0 & 0xFF;
        p = DS_ADDR(data_0210dc48) + (u32)idx * 0x1Cu;
        if ((u32)idx < 0xCU) {
            if (DS_FIELD_R(u8, p, 1) >= 3U) {
                if (DS_FIELD_R(s32, p, 0x10) == (arg0 >> 8)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
