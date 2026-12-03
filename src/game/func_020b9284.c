/* Converted from lsw2-cpp (func_020b9284) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;
    u16 pad;} W;
s32 func_020b9284(s32 arg0) {
    s32 i, j;
    ds_ptr p;
    for (i = 0; i < 3; i++) {
        p = DS_ADDR(data_0210daf4)[i + 2];
        if (p == NULL) {
            continue;
        }
        if (*(u8 *) (p + 0x25) == 1) {
            for (j = 0; j < 0x1D; j++) {
                if (*(u16 *) (p + 0x1C) == DS_ADDR(data_02100a00)[j].v) {
                    return j;
                }
            }
        }
        if (arg0 != 0) {
            return 0x1D;
        }
    }
    return 0x1D;
}
