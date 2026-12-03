/* Converted from lsw2-cpp (func_020ad21c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ad21c(ds_ptr arg0) {
    s32 temp_r1;
    s32 temp_r1_2;
    u8 var_r5;
    void *temp_r0;
    void *temp_r2;

    var_r5                       = 0;
    DS_FIELD_W(s32, arg0, 0x60, 0);
    if (func_02073034() > 0) {
        do {
            temp_r2 = (s32 *) (DS_ADDR(data_0210930c) + (var_r5 * 4));
            temp_r0 = DS_FIELD_R(ds_ptr, temp_r2, 0x4C);
            if (temp_r0 != NULL) {
                temp_r1                      = DS_FIELD_R(s32, arg0, 0x60) + DS_FIELD_R(s32, temp_r0, 0xB0);
                DS_FIELD_W(s32, arg0, 0x60, temp_r1);
                temp_r1_2                    = temp_r1 + DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, temp_r2, 0x4C), 0xB4);
                DS_FIELD_W(s32, arg0, 0x60, temp_r1_2);
                DS_FIELD_W(s32, arg0, 0x60, (s32) (temp_r1_2 + DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, temp_r2, 0x4C), 0xB8)));
            }
            var_r5 += 1;
        } while ((s32) var_r5 < func_02073034());
    }
    DS_FIELD_W(s16, arg0, 0x68, (s16) DS_GLOBAL(u8, data_02104344));
}
