/* Converted from lsw2-cpp (func_0203a4c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203a4c4(ds_ptr arg0) {
    s32 temp_r0;
    u32 temp_r1;
    s8 *var_r0;
    s8 *var_r1;
    s8 *var_r1_2;

    DS_FIELD_W(s8, arg0, 0x24, 1);
    var_r0                      = DS_FIELD_R(ds_ptr, arg0, 0x10);
    var_r1                      = var_r0;
    if (var_r0 != NULL) {
        var_r1 = var_r0 - 4;
    }
    if (var_r1 == NULL) {
        return;
    }
    var_r1_2 = var_r0;
    if (var_r0 != NULL) {
        var_r1_2 = var_r0 - 4;
    }
    if (DS_FIELD_R(s32, var_r1_2, 0x194) != 0) {
        if (var_r0 != NULL) {
            var_r0 -= 4;
        }
        DS_VCALL(var_r0, 0x3C, s32(*)(ds_ptr, ds_ptr), var_r0, DS_FIELD_R(ds_ptr, arg0, 4));
        return;
    }
    temp_r0 = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xAD0), 0x10);
    if (temp_r0 == 0) {
        return;
    }
    temp_r1 = DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, arg0, 4), 0x5DA);
    if ((u32) temp_r1 >= 4U) {
        return;
    }
    func_0209d118(temp_r0, (u8) temp_r1);
}
