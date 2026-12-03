/* Converted from lsw2-cpp (func_02038bfc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02038bfc(ds_ptr arg0) {
    void *temp_r2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe0b4));
    temp_r2                        = DS_FIELD_R(ds_ptr, arg0, 0x1C);
    if (temp_r2 != NULL) {
        DS_FIELD_W(s32, temp_r2, 8, (s32) (DS_FIELD_R(s32, temp_r2, 8) | 2));
        DS_FIELD_W(ds_ptr, arg0, 0x1C, NULL);
        DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 0x10), 0x1AD, 0);
    }
    if (DS_FIELD_R(s32, DS_ADDR(data_0210930c), 0x68) != 0) {
        func_02016634(DS_FIELD_R(ds_ptr, arg0, 0x10));
    }
    func_0205e84c(arg0);
    return arg0;
}
