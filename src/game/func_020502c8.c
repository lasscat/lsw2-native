/* Converted from lsw2-cpp (func_020502c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020502c8(ds_ptr arg0, ds_ptr arg1) {
    s32 temp_r1;
    s32 var_r3;
    void **var_r2;
    ds_ptr temp_r1_2;
    void *var_ip;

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
            var_r3 = temp_r1 & ~0x80000000;
            if (var_r3 != 0) {
                var_r3 += 4;
            }
            if (var_r2 != NULL) {
                var_ip    = *var_r2;
                temp_r1_2 = arg0 + 0x14;
                if (var_ip != temp_r1_2) {
                    do {
                        var_r2 = var_ip + 4;
                        var_ip = DS_FIELD_R(ds_ptr, var_ip, 4);
                    } while (var_ip != temp_r1_2);
                }
                *var_r2 = DS_FIELD_R(ds_ptr, arg0, 0x18);
            }
            if (var_r3 != 0) {
                DS_FIELD_W(ds_ptr, arg0, 0x14, (void **) var_r3);
                DS_FIELD_W(ds_ptr, arg0, 0x18, (void *) *(s32 *) var_r3);
                *(s32 *) var_r3             = (void *) (arg0 + 0x14);
            } else {
                DS_FIELD_W(ds_ptr, arg0, 0x14, NULL);
                DS_FIELD_W(ds_ptr, arg0, 0x18, NULL);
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
