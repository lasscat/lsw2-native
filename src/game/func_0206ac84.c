/* Converted from lsw2-cpp (func_0206ac84) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0206ac84(ds_ptr p) {
    u8 i;
    func_02062694(p, 0, 0);
    DS_FIELD_W(s32, p, 0x0, DS_ADDR(data_020fe83c));
    DS_FIELD_W(u8, p, 0x6, 0);
    DS_FIELD_W(u8, p, 0x7, 0);
    DS_FIELD_W(u8, p, 0x8, 0);
    for (i = 0; i < 4; i++) {
        DS_FIELD_W(u16, p, 0xa + (u32)i * 2, 0);
    }
    return (s32)p;
}
