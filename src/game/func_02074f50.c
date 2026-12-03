/* Converted from lsw2-cpp (func_02074f50) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02074f50(ds_ptr arg0, ds_ptr arg1) {
    void *temp_r2;
    void *temp_r2_2;

    temp_r2 = DS_FIELD_R(ds_ptr, arg1, 0x34);
    if (temp_r2 != NULL) {
        DS_FIELD_W(ds_ptr, temp_r2, 0x38, (void *) DS_FIELD_R(ds_ptr, arg1, 0x38));
    } else {
        *arg0 = DS_FIELD_R(ds_ptr, arg1, 0x38);
    }
    temp_r2_2 = DS_FIELD_R(ds_ptr, arg1, 0x38);
    if (temp_r2_2 != NULL) {
        DS_FIELD_W(ds_ptr, temp_r2_2, 0x34, (void *) DS_FIELD_R(ds_ptr, arg1, 0x34));
    }
}
