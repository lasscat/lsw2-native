/* Converted from lsw2-cpp (func_0205e2a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205e2a4(s32 arg0) {
    void *temp_r1;
    void *var_r0;
    void *var_r1;

    temp_r1 = DS_FIELD_R(ds_ptr, arg0, 0x18);
    if (temp_r1 != NULL) {
        var_r0 = temp_r1;
        if (temp_r1 != NULL) {
            var_r0 = temp_r1 - 4;
        }
        var_r1 = DS_FIELD_R(ds_ptr, temp_r1, 4);
        if (var_r1 != NULL) {
            var_r1 -= 4;
        }
        if (var_r1 != NULL) {
            var_r1 += 4;
        }
        DS_FIELD_W(ds_ptr, arg0, 0x18, var_r1);
        DS_FIELD_W(s32, var_r0, 4, 0);
        DS_FIELD_W(s32, var_r0, 8, 0);
        DS_FIELD_W(s32, var_r0, 0xC, 0);
        DS_FIELD_W(s32, var_r0, 0x10, 0);
        DS_FIELD_W(s32, var_r0, 0x14, 0);
        DS_FIELD_W(u16, arg0, 0x1E, (u16) (DS_FIELD_R(u16, arg0, 0x1E) - 1));
        return (s32) var_r0;
    }
    func_0205e334(arg0);
    return func_0205e2a4(arg0);
}
