/* Converted from lsw2-cpp (func_02055ec0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02055ec0(ds_ptr arg0, ds_ptr arg1) {
    void **temp_r0;

    if (DS_FIELD_R(u8, arg1, 2) != 0) {
        temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
        if (temp_r0 == NULL) {
            return;
        }
        DS_FIELD_R(ds_ptr, *temp_r0, 0x40)(temp_r0, 0);
        return;
    }
    func_0206769c(DS_FIELD_R(s32, arg0, 4) + 0x28, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
}
