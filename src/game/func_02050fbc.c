/* Converted from lsw2-cpp (func_02050fbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02050fbc(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_vec3 f;
    ds_vec3 c;
    ds_ptr temp;

    f.x                         = DS_FIELD_R(s16, arg0, 0) << 0xC;
    f.y                         = DS_FIELD_R(s16, arg0, 2) << 0xC;
    f.z                         = DS_FIELD_R(s16, arg0, 4) << 0xC;
    c.x                         = DS_FIELD_R(u16, arg0, 0xA) << 0xC;
    c.y                         = DS_FIELD_R(u16, arg0, 0xC) << 0xC;
    c.z                         = DS_FIELD_R(u16, arg0, 0xE) << 0xC;
    temp                        = func_02096828(DS_ADDR(data_0210930c), f, c, 6, (u8) arg1, (u8) arg2);
    DS_FIELD_W(u8, temp, 0x1E, (u8) DS_FIELD_R(u8, arg0, 0x13));
    func_02097b98(temp, DS_FIELD_R(u8, arg0, 0x12), DS_FIELD_R(u16, arg0, 8), (DS_FIELD_R(u8, arg0, 0x14) == 1) ? 1 : 0);
    return 0;
}
