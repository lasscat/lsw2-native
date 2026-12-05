/* Converted from lsw2-cpp (func_0201b07c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201b07c (384 bytes).
 * Names and types are inferred from the binary.
 */

void func_0201b07c(ds_ptr arg0) {
    ds_ptr temp_r0;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 var_ip;
    s8 var_lr;
    s8 var_lr_2;
    u32 temp_lr_2;
    u8 temp_lr;
    ds_ptr var_r5;

    DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) & ~0x10000));
    temp_r0                   = func_0205ab44(DS_FIELD_R(u16, arg0, 0x1E));
    var_r5                    = temp_r0 + ((u32)DS_FIELD_R(s32, arg0, 0x24) << 1);
    func_0205ab44(DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 0x20), 2));
    var_ip = 1;
    do {
        temp_lr = DS_FIELD_R(u8, var_r5, 0);
        if ((u32) temp_lr < 0xF1U) {
            DS_FIELD_W(u8, arg0, 0x1B, temp_lr);
            var_ip                      = 0;
            DS_FIELD_W(u8, arg0, 0x18, (u8) DS_FIELD_R(u8, var_r5, 1));
        } else {
            temp_lr_2 = temp_lr - 0xF5;
            switch (temp_lr_2) {
                default:
                    break;
                case 10:
                    var_ip                    = 0;
                    DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) | 0x10000));
                    break;
                case 9:
                    DS_FIELD_W(u8, arg0, 0x18, 1U);
                    var_ip                      = 0;
                    break;
                case 8:
                    temp_r5                      = DS_FIELD_R(s32, arg0, 0x28) + DS_FIELD_R(u8, var_r5, 1);
                    DS_FIELD_W(s32, arg0, 0x24, temp_r5);
                    var_r5                       = temp_r0 + ((u32)temp_r5 << 1);
                    break;
                case 7:
                    if (((u32) (DS_FIELD_R(s32, arg0, 0x10) * 8) >> 0x1F) == 0) {
                        var_lr = (s8) DS_FIELD_R(u8, var_r5, 1);
                    } else {
                        var_lr = 0 - DS_FIELD_R(u8, var_r5, 1);
                    }
                    DS_FIELD_W(s32, arg0, 0x54, (s32) (DS_FIELD_R(s32, arg0, 0x54) + (var_lr << 0x10)));
                    temp_r5_2                    = DS_FIELD_R(s32, arg0, 0x24) + 1;
                    DS_FIELD_W(s32, arg0, 0x24, temp_r5_2);
                    var_r5                       = temp_r0 + ((u32)temp_r5_2 << 1);
                    break;
                case 6:
                    if (((u32) (DS_FIELD_R(s32, arg0, 0x10) * 4) >> 0x1F) == 0) {
                        var_lr_2 = (s8) DS_FIELD_R(u8, var_r5, 1);
                    } else {
                        var_lr_2 = 0 - DS_FIELD_R(u8, var_r5, 1);
                    }
                    DS_FIELD_W(s32, arg0, 0x58, (s32) (DS_FIELD_R(s32, arg0, 0x58) + (var_lr_2 << 0x10)));
                    temp_r5_3                    = DS_FIELD_R(s32, arg0, 0x24) + 1;
                    DS_FIELD_W(s32, arg0, 0x24, temp_r5_3);
                    var_r5                       = temp_r0 + ((u32)temp_r5_3 << 1);
                    break;
                case 1:
                    temp_r5_4                    = DS_FIELD_R(s32, arg0, 0x24) + 1;
                    DS_FIELD_W(s32, arg0, 0x24, temp_r5_4);
                    var_r5                       = temp_r0 + ((u32)temp_r5_4 << 1);
                    break;
            }
        }
    } while (var_ip == 1);
}
