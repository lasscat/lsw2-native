/* Converted from lsw2-cpp (func_0201c230) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0201c230(ds_ptr arg0) {
    ds_ptr temp_r0;
    s32 temp_r1;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fd164));
    temp_r0                        = DS_FIELD_R(ds_ptr, arg0, 0x80);
    if (temp_r0 != 0u) {
        temp_r1                      = DS_FIELD_R(s32, temp_r0, 4) - 1;
        DS_FIELD_W(s32, temp_r0, 4, temp_r1);
        if ((temp_r1 == 0) && (temp_r0 != 0u)) {
            DS_VCALL(temp_r0, 4, s32 (*)(ds_ptr), temp_r0);
        }
    }
    func_0201ad00(arg0);
    return arg0;
}
