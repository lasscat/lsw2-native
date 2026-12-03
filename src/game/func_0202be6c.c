/* Converted from lsw2-cpp (func_0202be6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202be6c(ds_ptr arg0) {
    func_0205d7d8(arg0, DS_ADDR(data_02101b38));
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdc0c));
    DS_FIELD_W(s32, arg0, 0x18, 0);
    DS_FIELD_W(s32, arg0, 0x1C, 0);
    DS_FIELD_W(s32, arg0, 0x20, 0);
    DS_FIELD_W(s32, arg0, 0x24, 0);
    func_02029520(arg0 + 0x28);
    return arg0;
}
