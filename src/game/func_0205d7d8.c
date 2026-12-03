/* Converted from lsw2-cpp (func_0205d7d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205d7d8(ds_ptr arg0, s32 arg1) {
    func_0205d378(arg0, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe65c));
    DS_FIELD_W(s32, arg0, 0x14, arg1);
    func_0205d568(arg0);
    return arg0;
}
