/* Converted from lsw2-cpp (func_020bbe10) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bbe10(s32 arg0) {
    void **var_r0;
    void *temp;
    if (arg0 != 0) {
        void **var_r3;
        if (DS_FIELD_R(s32, DS_ADDR(data_0210e1ec), 0x4F8) != 0) {
            var_r3 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210e1ec), 0x4FC);
        } else {
            var_r3 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210e1ec), 0x500);
        }
        if (var_r3 == DS_FIELD_R(ds_ptr, DS_ADDR(data_0210e1ec), 0x500)) {
            return;
        }
        do {
            void *temp_r2                    = DS_FIELD_R(ds_ptr, var_r3, 0);
            DS_FIELD_W(s32, temp_r2, 0x384, (s32) (DS_FIELD_R(s32, temp_r2, 0x384) | 0x80000000));
            var_r3                           = DS_FIELD_R(ds_ptr, var_r3, 4);
        } while (var_r3 != DS_FIELD_R(ds_ptr, DS_ADDR(data_0210e1ec), 0x500));
        return;
    }
    if (DS_FIELD_R(s32, DS_ADDR(data_0210e1ec), 0x4F8) == 0) {
        return;
    }
    do {
        if (DS_FIELD_R(s32, DS_ADDR(data_0210e1ec), 0x4F8) != 0) {
            var_r0 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210e1ec), 0x4FC);
        } else {
            var_r0 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210e1ec), 0x500);
        }
        temp = *var_r0;
        if (temp != NULL) {
            func_020bc190(temp);
            func_0205e84c(temp);
        }
    } while (DS_FIELD_R(s32, DS_ADDR(data_0210e1ec), 0x4F8) != 0);
}
