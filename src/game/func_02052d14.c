/* Converted from lsw2-cpp (func_02052d14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02052d14(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_vec3 a;
    ds_vec3 b;
    s32 temp;
    a.x = DS_FIELD_R(s16, arg0, 0x0) << 0xC;
    a.y = DS_FIELD_R(s16, arg0, 0x2) << 0xC;
    a.z = DS_FIELD_R(s16, arg0, 0x4) << 0xC;
    b.x = DS_FIELD_R(u16, arg0, 0x8) << 0xC;
    b.y = DS_FIELD_R(u16, arg0, 0xa) << 0xC;
    b.z = DS_FIELD_R(u16, arg0, 0xc) << 0xC;
    temp = func_02096828(DS_ADDR(data_0210930c), a, b, 0xC, (u8)arg1, (u8)arg2);
    func_0209820c(temp, DS_FIELD_R(u8, arg0, 0xE), DS_FIELD_R(u8, arg0, 0xF),
                  arg0 + 0x12, (u8)(DS_FIELD_R(u8, arg0, 0x10) != 0));
    DS_FIELD_W(u8, temp, 0x2D, (u8)(DS_FIELD_R(u8, arg0, 0x11) != 0));
    return 0;
}
