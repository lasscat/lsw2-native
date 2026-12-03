/* Converted from lsw2-cpp (func_0205e874) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205e874(ds_ptr arg0, u16 arg1) {
    s32 temp_r0;

    DS_FIELD_W(s32, arg0, 0, 0);
    DS_FIELD_W(u16, arg0, 4, arg1);
    DS_FIELD_W(s16, arg0, 6, 0);
    temp_r0                   = func_0205e818(DS_FIELD_R(u16, arg0, 4) * 4, 0, 4);
    DS_FIELD_W(s32, arg0, 0, temp_r0);
    func_0205e624(temp_r0, 0, DS_FIELD_R(u16, arg0, 4) * 4);
    return arg0;
}
