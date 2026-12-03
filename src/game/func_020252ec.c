/* Converted from lsw2-cpp (func_020252ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020252ec(ds_ptr arg0) {
    void *temp_r1;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fda18));
    temp_r1                        = DS_FIELD_R(ds_ptr, arg0, 0x21C);
    if (temp_r1 != NULL) {
        DS_FIELD_W(s32, temp_r1, 8, (s32) (DS_FIELD_R(s32, temp_r1, 8) | 2));
    }
    func_020120ac(arg0);
    func_0205e84c(arg0);
    return arg0;
}
