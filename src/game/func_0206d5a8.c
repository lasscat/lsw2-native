/* Converted from lsw2-cpp (func_0206d5a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0206d5a8(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe8bc));
    if (DS_FIELD_R(s32, arg0, 0x18) != 0) {
        func_0205ab6c(0x1247);
    }
    func_0206d5ec(arg0);
    func_02062748(arg0);
    return arg0;
}
