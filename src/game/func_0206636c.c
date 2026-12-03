/* Converted from lsw2-cpp (func_0206636c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206636c(ds_ptr arg0, ds_ptr arg1_va, s32 arg2, ds_ptr arg3, s32 arg4, s32 arg5) {
    s32 *arg1 = (arg1_va != 0u) ? DS_PTR(s32, arg1_va) : NULL;
    s32 temp_r5;
    s32 temp_r4;
    s32 var_r6;

    if (arg2-- == 0) {
        return;
    }
    do {
        temp_r5 = DS_FIELD_R(s32, arg0, 0x28);
        temp_r4 = temp_r5 / 4;
        var_r6  = temp_r4 - 1;
        {
            s32 *var_r5 = (s32 *) ((arg5 * temp_r5) + arg4);
            if (temp_r4 != 0) {
                do {
                    *var_r5 = *arg1;
                    arg1 += 1;
                    var_r5 += 1;
                } while (var_r6--);
            }
        }
        if (DS_FIELD_R(s32, arg0, 0x2C) == 1) {
            *arg3 = (u16) arg5;
        } else {
            if (DS_FIELD_R(s32, arg0, 0x10) == -1) {
                *arg3 = (u16) (arg5 | (*arg3 & 0xF000));
            } else {
                *arg3 = (u16) (arg5 | DS_FIELD_R(s32, arg0, 0x14));
            }
        }
        arg3 += DS_FIELD_R(s32, arg0, 0x24);
        arg5 += 1;
    } while (arg2--);
}
