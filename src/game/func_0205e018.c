/* Converted from lsw2-cpp (func_0205e018) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205e018(ds_ptr arg0) {
    void *temp_r2;

    temp_r2 = DS_FIELD_R(ds_ptr, arg0, 0x18);
    if (temp_r2 != NULL) {
        DS_FIELD_W(ds_ptr, arg0, 0x18, (void *) DS_FIELD_R(ds_ptr, temp_r2, 4));
        DS_FIELD_W(s32, temp_r2, 0, 0);
        DS_FIELD_W(ds_ptr, temp_r2, 4, NULL);
        DS_FIELD_W(s32, temp_r2, 8, 0);
        DS_FIELD_W(u16, arg0, 0x1E, (u16) (DS_FIELD_R(u16, arg0, 0x1E) - 1));
        return temp_r2;
    }
    func_0205e0a0(arg0);
    return func_0205e018(arg0);
}
