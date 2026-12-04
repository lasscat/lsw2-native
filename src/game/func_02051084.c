/* Converted from lsw2-cpp (func_02051084) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02051084(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_vec3 f;
    ds_vec3 c;
    ds_ptr temp;

    f.x  = DS_FIELD_R(s16, arg0, 0) << 0xC;
    f.y  = DS_FIELD_R(s16, arg0, 2) << 0xC;
    f.z  = DS_FIELD_R(s16, arg0, 4) << 0xC;
    c.x  = DS_FIELD_R(u16, arg0, 8) << 0xC;
    c.y  = DS_FIELD_R(u16, arg0, 0xA) << 0xC;
    c.z  = DS_FIELD_R(u16, arg0, 0xC) << 0xC;
    temp = func_02096828(DS_ADDR(data_0210930c), f, c, 7, (u8) arg1, (u8) arg2);
    func_020982fc(temp, DS_FIELD_R(u8, arg0, 0xE), DS_FIELD_R(u8, arg0, 0xF));
    return 0;
}
