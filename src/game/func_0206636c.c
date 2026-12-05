/* Converted from lsw2-cpp (func_0206636c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206636c(ds_ptr arg0, ds_ptr arg1_va, s32 arg2, ds_ptr arg3, s32 arg4, s32 arg5) {
    ds_ptr arg1 = arg1_va;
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
            ds_ptr var_r5 = (u32) arg5 * (u32) temp_r5 + (u32) arg4;
            if (temp_r4 != 0) {
                do {
                    DS_FIELD_W(s32, var_r5, 0x0, DS_FIELD_R(s32, arg1, 0x0));
                    arg1 += 4;
                    var_r5 += 4;
                } while (var_r6--);
            }
        }
        if (DS_FIELD_R(s32, arg0, 0x2C) == 1) {
            DS_FIELD_W(u16, arg3, 0x0, (u16) arg5);
        } else {
            if (DS_FIELD_R(s32, arg0, 0x10) == -1) {
                DS_FIELD_W(u16, arg3, 0x0, (u16) (arg5 | (DS_FIELD_R(u16, arg3, 0x0) & 0xF000)));
            } else {
                DS_FIELD_W(u16, arg3, 0x0, (u16) (arg5 | DS_FIELD_R(s32, arg0, 0x14)));
            }
        }
        /* ldr r4,[r0,#0x24]; add r3,r3,r4,lsl #1 */
        arg3 += (u32) DS_FIELD_R(s32, arg0, 0x24) << 1;
        arg5 += 1;
    } while (arg2--);
}
