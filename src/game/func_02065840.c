/* Converted from lsw2-cpp (func_02065840) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02065840(ds_ptr arg0, ds_ptr arg1) {
    s32 var_r1;
    s32 var_r5;
    u8 *var_r6;
    u16 var_r2;

    var_r6 = DS_PTR(u8, arg1);
    var_r2 = *var_r6;
    var_r5 = 0;
    if (var_r2 != 0) {
        do {
            if (var_r2 == 0x40) {
                var_r6 += 1;
                var_r5 += func_02065840(arg0, (u32)DS_ADDR(data_021046fc) + ((u32)(*var_r6 - 0x31) << 6));
            } else {
                if ((u32) var_r2 < 0xF0U) {
                    var_r1 = DS_FIELD_R(s32, arg0, 4);
                } else {
                    var_r6 += 1;
                    var_r1 = DS_FIELD_R(s32, arg0, 8);
                    var_r2 = (u16) (*var_r6 * 0x101);
                }
                var_r5 += func_02066434(arg0, var_r1, var_r2);
            }
            var_r6 += 1;
            var_r2 = *var_r6;
        } while (var_r2 != 0);
    }
    return var_r5;
}
