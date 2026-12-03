/* Converted from lsw2-cpp (func_02072e68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s16 x;
    s16 y;} P;
void func_02072e68(u32 arg0) {
    s32 var_r9 = 0;
    u32 var_r0;
    do {
        if (DS_ADDR(data_02104d34)[var_r9] == 0) {
            var_r0 = (u32) func_0205e80c(0x80, 0, 4);
            if (var_r0 != 0) {
                var_r0 = (u32) func_0201abbc(var_r0, arg0);
            }
            DS_ADDR(data_02104d34)[var_r9] = var_r0;
            clearDataAndInstructionCache(DS_ADDR(data_02104d34)[var_r9], DS_ADDR(data_020edfee));
            func_0201b254(DS_ADDR(data_02104d34)[var_r9], 0);
            func_0201c1e4(DS_ADDR(data_02104d34)[var_r9], DS_ADDR(data_020edff4)[var_r9].x, DS_ADDR(data_020edff4)[var_r9].y);
        }
        var_r9 += 1;
    } while (var_r9 < 3);
}
