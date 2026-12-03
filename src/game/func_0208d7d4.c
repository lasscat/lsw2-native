/* Converted from lsw2-cpp (func_0208d7d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 a;
    u8 b;} Pair;

s32 func_0208d7d4(s32 arg0, s32 arg1) {
    s32 temp_r0;
    u16 i;

    temp_r0 = func_0208d710();
    i       = 0;
    do {
        u8 a = DS_ADDR(data_020f1fba)[i].a;
        if ((temp_r0 & (1 << a)) && (arg1 & (1 << DS_ADDR(data_020f1fba)[i].b))) {
            return 0;
        }
        if ((temp_r0 & (1 << DS_ADDR(data_020f1fba)[i].b)) && (arg1 & (1 << a))) {
            return 0;
        }
        i += 1;
    } while (DS_ADDR(data_020f1fba)[i].a != 7);
    return 1;
}
