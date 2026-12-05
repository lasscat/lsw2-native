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
        if (DS_FIELD_R(u32, DS_ADDR(data_02104d34), (u32)var_r9 * 4) == 0) {
            var_r0 = (u32) func_0205e80c(0x80, 0, 4);
            if (var_r0 != 0) {
                var_r0 = (u32) func_0201abbc(var_r0, arg0);
            }
            DS_FIELD_W(u32, DS_ADDR(data_02104d34), (u32)var_r9 * 4, var_r0);
            /* ARM keeps the just-stored value in r0 for this call (str r0,[r8,r9,lsl#2]
             * then mov r1,r11; bl clearDataAndInstructionCache): pass var_r0 directly
             * instead of adding a seventh `lsl #2` re-read. */
            clearDataAndInstructionCache(var_r0, DS_ADDR(data_020edfee));
            func_0201b254(DS_FIELD_R(u32, DS_ADDR(data_02104d34), (u32)var_r9 * 4), 0);
            func_0201c1e4(DS_FIELD_R(u32, DS_ADDR(data_02104d34), (u32)var_r9 * 4),
                          DS_FIELD_R(s16, DS_ADDR(data_020edff4), (u32)var_r9 * 4),
                          DS_FIELD_R(s16, DS_ADDR(data_020edff4), (u32)var_r9 * 4 + 2));
        }
        var_r9 += 1;
    } while (var_r9 < 3);
}
