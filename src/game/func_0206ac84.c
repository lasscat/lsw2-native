/* Converted from lsw2-cpp (func_0206ac84) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0206ac84(ds_ptr p) {
    u8 i;
    func_02062694(p, 0, 0);
    *(s32 *) p             = DS_ADDR(data_020fe83c);
    *(u8 *) (p + 6) = 0;
    *(u8 *) (p + 7) = 0;
    *(u8 *) (p + 8) = 0;
    for (i = 0; i < 4; i++) {
        *(u16 *) (p + 0xa + i * 2) = 0;
    }
    return p;
}
