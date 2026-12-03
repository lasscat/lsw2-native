/* Converted from lsw2-cpp (func_020342b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020342b8(ds_ptr arg0) {
    void *temp_r2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdf10));
    temp_r2                        = DS_FIELD_R(ds_ptr, arg0, 0x4C);
    if (temp_r2 != NULL) {
        DS_FIELD_W(s32, temp_r2, 8, (s32) (DS_FIELD_R(s32, temp_r2, 8) | 2));
        DS_FIELD_W(ds_ptr, arg0, 0x4C, NULL);
    }
    if (DS_FIELD_R(s32, arg0, 0x50) != 0) {
        func_020b973c();
        DS_FIELD_W(s32, arg0, 0x50, 0);
    }
    func_0202f9f4(arg0);
    func_0205e84c(arg0);
    return arg0;
}
