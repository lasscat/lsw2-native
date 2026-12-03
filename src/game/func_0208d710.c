/* Converted from lsw2-cpp (func_0208d710) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_0208d710(u16 arg0) {
    u32 res = 0;
    u8 i;
    u16 j;

    for (i = 0; i < 7; i++) {
        for (j = 0; DS_ADDR(data_020ff4dc)[i][j] != 0xFA; j++) {
            if (arg0 == DS_ADDR(data_020ff4dc)[i][j]) {
                res |= 1 << i;
                break;
            }
        }
    }
    return res;
}
