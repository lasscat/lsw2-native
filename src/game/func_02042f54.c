/* Converted from lsw2-cpp (func_02042f54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02042f54(ds_ptr arg0) {
    s32 *p;

    DS_FIELD_W(u8, arg0, 0xD, 0);
    p                          = (s32 *) ((s8 *) DS_FIELD_R(ds_ptr, arg0, 4) + 0x60);
    if (p != DS_ADDR(data_020ff9b4)) {
        p[0] = DS_ADDR(data_020ff9b4)[0];
        p[1] = DS_ADDR(data_020ff9b4)[1];
        p[2] = DS_ADDR(data_020ff9b4)[2];
    }
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 4), 0x6BA, 1);
    func_02004acc(DS_FIELD_R(ds_ptr, arg0, 4));
}
