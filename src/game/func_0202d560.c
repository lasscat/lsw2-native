/* Converted from lsw2-cpp (func_0202d560) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202d560 (144 bytes). */

void func_0202d560(ds_ptr arg0, s32 arg1) {
    s32 off  = DS_FIELD_R(u8, DS_ADDR(data_020ff7de), (u32)DS_FIELD_R(u8, arg0, 1) << 3);
    s8 level = 0;
    s16 val  = DS_FIELD_R(s16, arg0, 4);

    off <<= 4;
    if (val > DS_FIELD_R(s16, DS_ADDR(data_020f6a6c), off)) {
        if (val > DS_FIELD_R(s16, DS_ADDR(data_020f6a70), off)) {
            if (val > DS_FIELD_R(s16, DS_ADDR(data_020f6a72), off)) {
                DS_FIELD_W(s16, arg0, 4, DS_FIELD_R(s16, DS_ADDR(data_020f6a72), off));
            }
            level = 3;
        } else if (val > DS_FIELD_R(s16, DS_ADDR(data_020f6a6e), off)) {
            level = 2;
        } else {
            level = 1;
        }
    }
    if (level != DS_FIELD_R(u8, arg0, 2)) {
        func_0202d5f0(arg0, arg1, level);
    }
}
