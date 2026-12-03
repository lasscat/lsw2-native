/* Converted from lsw2-cpp (func_02044e80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02044e80(ds_ptr arg0) {
    void *temp_r1;

    if (!(DS_FIELD_R(u8, arg0, 0xC) & 2)) {
        return;
    }
    if (!(DS_GLOBAL(s32, data_02104d90) & 1) && (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, arg0, 4), 0x5D6) == 0)) {
        func_02044ed0();
        return;
    }
    temp_r1                      = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_FIELD_W(s32, temp_r1, 8, (s32) (DS_FIELD_R(s32, temp_r1, 8) | 0x200));
}
