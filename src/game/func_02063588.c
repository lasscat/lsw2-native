/* Converted from lsw2-cpp (func_02063588) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02063588(void) {
    s32 flags;
    s32 count;
    s32 i;
    u8 *p;
    u8 *q;

    if (game_save_read_blocks(0, 2, DS_ADDR(data_02104364)) == 0) {
        return 1;
    }
    flags = 0;
    if (func_02063510(DS_ADDR(data_02104364), 0x20) != 0) {
        flags |= 8;
    }
    count = 0;
    p     = DS_PTR(u8, DS_ADDR(data_020edc58));
    q     = DS_PTR(u8, DS_ADDR(data_02104364));
    for (i = 0; i < 8; i++) {
        if (*q != *p) {
            count += 1;
            flags |= 4;
        }
        p += 1;
        q += 1;
    }
    if (count == 8) {
        flags &= ~8;
    }
    return flags;
}
