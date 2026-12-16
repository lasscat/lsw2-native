/* Converted from lsw2-cpp (func_02089a78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02089a78(ds_ptr arg0) {
    s32 var_r2;
    s32 var_r8;
    u16 var_r6;
    u16 var_r7;
    ds_ptr temp_r2;

    if (DS_FIELD_R(s8, arg0, 0x290A) == -1) {
        return;
    }
    var_r8 = 0;
    do {
        if (var_r8 != 0xB) {
            if (DS_FIELD_R(s32, (arg0 + ((var_r8 >> 5) * 4)), 0x2870) & (1 << (var_r8 & 0x1F))) {
                var_r2 = 1;
            } else {
                var_r2 = 0;
            }
            game_save_set_flag(DS_ADDR(data_02104d90), var_r8, var_r2);
        }
        var_r8 = (s32) (u16) (var_r8 + 1);
    } while ((u32) var_r8 < 0x39U);
    var_r6 = 0;
    do {
        func_02086234(DS_ADDR(data_02104d90), var_r6, DS_FIELD_R(u8, (arg0 + var_r6), 0x2878));
        var_r6 += 1;
    } while ((u32) var_r6 < 0x39U);
    var_r7 = 0;
    do {
        temp_r2 = arg0 + var_r7;
        if (((DS_FIELD_R(u8, temp_r2, 0x28B1) != 0) && (game_save_is_extra_enabled(DS_ADDR(data_02104d90), var_r7) == 0)) ||
            ((DS_FIELD_R(u8, temp_r2, 0x28B1) == 0) && (game_save_is_extra_enabled(DS_ADDR(data_02104d90), var_r7) != 0))) {
            func_02086810(DS_ADDR(data_02104d90), var_r7, 0);
        }
        var_r7 += 1;
    } while ((u32) var_r7 < 0x12U);
}
