/* Converted from lsw2-cpp (func_0201c1f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0201c1f8(ds_ptr arg0) {
    func_0201ab20();
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fd164));
    DS_FIELD_W(s32, arg0, 0x80, 0);
    DS_FIELD_W(s32, arg0, 0x84, 0);
    DS_FIELD_W(s32, arg0, 0x88, 0);
    DS_FIELD_W(s32, arg0, 0x8C, 0);
    DS_FIELD_W(s32, arg0, 0x90, 0);
    return arg0;
}
