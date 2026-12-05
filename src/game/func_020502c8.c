/* Converted from lsw2-cpp (func_020502c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020502c8(ds_ptr arg0, ds_ptr arg1) {
    s32 temp_r1;
    ds_ptr var_r3;
    ds_ptr var_r2;
    ds_ptr temp_r1_2;
    ds_ptr var_ip;

    if (DS_FIELD_R(s32, arg1, 0x10) != 0) {
        DS_FIELD_W(s8, arg0, 0, 1);
        if ((arg0 + 4) != (arg1 + 0x18)) {
            DS_FIELD_W(s32, arg0, 4, (s32) DS_FIELD_R(s32, arg1, 0x18));
            DS_FIELD_W(s32, arg0, 8, (s32) DS_FIELD_R(s32, arg1, 0x1C));
            DS_FIELD_W(s32, arg0, 0xC, (s32) DS_FIELD_R(s32, arg1, 0x20));
        }
        temp_r1 = DS_FIELD_R(s32, arg1, 0x10);
        if (temp_r1 & 0x80000000) {
            var_r2 = DS_FIELD_R(ds_ptr, arg0, 0x14);
            var_r3 = (ds_ptr) (temp_r1 & 0x7fffffff);
            if (var_r3 != 0u) {
                var_r3 += 4;
            }
            if (var_r2 != 0u) {
                var_ip    = DS_FIELD_R(ds_ptr, var_r2, 0);
                temp_r1_2 = (u32)arg0 + 0x14;
                if (var_ip != temp_r1_2) {
                    do {
                        var_r2 = (u32)var_ip + 4;
                        var_ip = DS_FIELD_R(ds_ptr, var_ip, 4);
                    } while (var_ip != temp_r1_2);
                }
                DS_FIELD_W(ds_ptr, var_r2, 0, DS_FIELD_R(ds_ptr, arg0, 0x18));
            }
            if (var_r3 != 0u) {
                DS_FIELD_W(ds_ptr, arg0, 0x14, var_r3);
                DS_FIELD_W(ds_ptr, arg0, 0x18, DS_FIELD_R(ds_ptr, var_r3, 0));
                DS_FIELD_W(ds_ptr, var_r3, 0, (u32)arg0 + 0x14);
            } else {
                DS_FIELD_W(ds_ptr, arg0, 0x14, 0);
                DS_FIELD_W(ds_ptr, arg0, 0x18, 0);
            }
            DS_FIELD_W(s8, arg0, 1, 1);
            return;
        }
        DS_FIELD_W(s32, arg0, 0x10, temp_r1);
        DS_FIELD_W(s8, arg0, 1, 0);
        return;
    }
    DS_FIELD_W(s8, arg0, 0, 0);
}
