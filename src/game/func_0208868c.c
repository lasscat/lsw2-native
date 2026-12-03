/* Converted from lsw2-cpp (func_0208868c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0208868c(ds_ptr arg0) {
    s32 temp_r0;
    s32 var_r4;
    u16 temp_r5;
    u16 temp_r6;
    u8 temp_r0_2;

    if (DS_FIELD_R(u16, arg0, 6) == 4) {
        return 4;
    }
    if (((u32) (DS_FIELD_R(u8, DS_ADDR(data_021044a4), 0) << 0x1B) >> 0x1F) != 0) {
        temp_r5 = DS_FIELD_R(u16, DS_ADDR(data_021044a4), 0x2A);
        temp_r6 = DS_FIELD_R(u16, DS_ADDR(data_021044a4), 0x2C);
        var_r4  = 0;
        do {
            temp_r0_2 = DS_FIELD_R(u8, (arg0 + var_r4), 0x11);
            if (((u32) temp_r5 >= (u32) (u16) (temp_r0_2 * 8)) && ((s32) temp_r5 < (s32) ((u16) (temp_r0_2 * 8) + 0x30)) &&
                ((u32) temp_r6 >= 0x90U) && ((s32) temp_r6 < 0xB8)) {
                temp_r0 = func_02088798(arg0, var_r4);
                if ((temp_r0 != 4) && (temp_r0 != DS_FIELD_R(u16, arg0, 6))) {
                    DS_FIELD_W(s16, arg0, 8, (s16) temp_r0);
                    DS_FIELD_W(s16, arg0, 0xA, (s16) var_r4);
                    return temp_r0;
                }
            }
            var_r4 += 1;
        } while (var_r4 < 3);
    }
    return 4;
}
