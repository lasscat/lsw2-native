/* Converted from lsw2-cpp (func_020481e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020481e4(ds_ptr arg0) {
    void *temp_r2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe3a8));
    if (DS_FIELD_R(s32, arg0, 0x24) != 0) {
        func_020b973c();
        DS_FIELD_W(s32, arg0, 0x24, 0);
    }
    temp_r2 = DS_FIELD_R(ds_ptr, arg0, 0x20);
    if (temp_r2 != NULL) {
        DS_FIELD_W(s32, temp_r2, 0x384, (s32) (DS_FIELD_R(s32, temp_r2, 0x384) | 0x80000000));
        DS_FIELD_W(ds_ptr, arg0, 0x20, NULL);
    }
    return arg0;
}
