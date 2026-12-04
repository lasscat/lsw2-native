/* Converted from lsw2-cpp (func_02097524) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02097524(ds_ptr arg0) {
    func_02096b44(arg0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff8bc));
    DS_FIELD_W(s32, arg0, 0x30, 0);
    DS_FIELD_W(s32, arg0, 0x34, 0);
    DS_FIELD_W(s32, arg0, 0x38, 0);
    DS_FIELD_W(s8, arg0, 0x3C, 0);
    DS_FIELD_W(s8, arg0, 0x1C, 3);
    return arg0;
}
