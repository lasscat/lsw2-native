/* Converted from lsw2-cpp (func_0200b2d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0200b2d0(ds_ptr arg0) {
    void *temp_r1;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fcd70));
    temp_r1                        = DS_FIELD_R(ds_ptr, arg0, 0xD4);
    if (temp_r1 != NULL) {
        DS_FIELD_W(s32, temp_r1, 8, (s32) (DS_FIELD_R(s32, temp_r1, 8) | 2));
    }
    func_020e47fc(arg0 + 0xD8, 3, 8, DS_ADDR(func_0200b24c));
    func_02017b54(arg0);
    func_0205e84c(arg0);
    return arg0;
}
