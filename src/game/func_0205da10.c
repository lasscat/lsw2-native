/* Converted from lsw2-cpp (func_0205da10) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205da10(ds_ptr arg0, ds_ptr arg1) {
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r3;
    void *var_r0;
    void *var_r0_2;
    void *var_r0_3;
    void *var_r1;
    void *var_r1_2;
    void *var_r1_3;
    ds_ptr var_r1_4;
    ds_ptr var_r4;
    void *var_r5;
    ds_ptr var_r6;

    var_r6 = arg1;
    var_r4 = var_r6;
    if (var_r6 != NULL) {
        var_r4 -= 4;
    }
    if (var_r4 == NULL) {
        return;
    }
    if ((DS_FIELD_R(ds_ptr, var_r4, 0x10) == NULL) && (DS_FIELD_R(ds_ptr, var_r4, 0x14) == NULL)) {

    } else {
        func_0205de84(arg0, var_r4);
    }
    temp_r3 = DS_FIELD_R(ds_ptr, var_r4, 0x10);
    if (temp_r3 != NULL) {
        DS_FIELD_W(ds_ptr, temp_r3, 0x14, (void *) DS_FIELD_R(ds_ptr, var_r4, 0x14));
        DS_FIELD_W(ds_ptr, temp_r3, 0xC, (void *) DS_FIELD_R(ds_ptr, var_r4, 0xC));
        var_r5                                                = temp_r3;
        DS_FIELD_W(ds_ptr, func_0205dcf8(arg0, var_r4, 1), 8, (void *) DS_FIELD_R(ds_ptr, var_r4, 8));
    } else {
        var_r5 = DS_FIELD_R(ds_ptr, var_r4, 0x14);
        if (var_r5 != NULL) {
            DS_FIELD_W(ds_ptr, var_r5, 0x10, temp_r3);
        } else {
            var_r1 = DS_FIELD_R(ds_ptr, var_r4, 8);
            if (var_r1 != NULL) {
                if (var_r1 != NULL) {
                    var_r1 -= 4;
                }
                var_r5                          = var_r1;
                DS_FIELD_W(ds_ptr, var_r1, 0xC, (void *) DS_FIELD_R(ds_ptr, var_r4, 0xC));
            } else {
                var_r5 = DS_FIELD_R(ds_ptr, var_r4, 0xC);
                if (var_r5 != NULL) {
                    if (var_r5 != NULL) {
                        var_r5 -= 4;
                    }
                    DS_FIELD_W(ds_ptr, var_r5, 8, var_r1);
                } else {
                    var_r5 = NULL;
                }
            }
        }
    }
    if (var_r5 == NULL) {
        DS_FIELD_W(ds_ptr, arg0, 8, NULL);
        DS_FIELD_W(ds_ptr, arg0, 4, NULL);
    } else {
        var_r1_2 = DS_FIELD_R(ds_ptr, var_r4, 8);
        if (var_r1_2 != NULL) {
            var_r1_2 -= 4;
        }
        if ((var_r1_2 != NULL) && (var_r1_2 != var_r5)) {
            var_r0 = var_r5;
            if (var_r5 != NULL) {
                var_r0 = var_r5 + 4;
            }
            DS_FIELD_W(ds_ptr, var_r1_2, 0xC, var_r0);
        }
        var_r1_3 = DS_FIELD_R(ds_ptr, var_r4, 0xC);
        if (var_r1_3 != NULL) {
            var_r1_3 -= 4;
        }
        if ((var_r1_3 != NULL) && (var_r1_3 != var_r5)) {
            var_r0_2 = var_r5;
            if (var_r5 != NULL) {
                var_r0_2 = var_r5 + 4;
            }
            DS_FIELD_W(ds_ptr, var_r1_3, 8, var_r0_2);
        }
        temp_r0  = DS_FIELD_R(ds_ptr, var_r4, 0x10);
        var_r1_4 = var_r4;
        if ((temp_r0 != NULL) && (temp_r0 != var_r5)) {
            DS_FIELD_W(ds_ptr, temp_r0, 0x14, var_r5);
        }
        temp_r0_2 = DS_FIELD_R(ds_ptr, var_r4, 0x14);
        if ((temp_r0_2 != NULL) && (temp_r0_2 != var_r5)) {
            DS_FIELD_W(ds_ptr, temp_r0_2, 0x10, var_r5);
        }
        if (var_r4 != NULL) {
            var_r1_4 = var_r4 + 4;
        }
        if (var_r1_4 == DS_FIELD_R(ds_ptr, arg0, 4)) {
            var_r0_3 = var_r5;
            if (var_r5 != NULL) {
                var_r0_3 = var_r5 + 4;
            }
            DS_FIELD_W(ds_ptr, arg0, 4, var_r0_3);
        }
        if (var_r4 != NULL) {
            var_r4 += 4;
        }
        if (var_r4 == DS_FIELD_R(ds_ptr, arg0, 8)) {
            if (var_r5 != NULL) {
                var_r5 += 4;
            }
            DS_FIELD_W(ds_ptr, arg0, 8, var_r5);
        }
    }
    if (var_r6 != NULL) {
        var_r6 -= 4;
    }
    func_0205e310(DS_FIELD_R(s32, arg0, 0x14), var_r6);
}
