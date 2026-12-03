/* Converted from lsw2-cpp (func_02094380) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02094380(ds_ptr arg0) {
    func_0205d6f8(arg0, 0x1E);
    func_0205d6f8(arg0 + 0x38, 0xA);
    func_0205d6f8(arg0 + 0x70, 0xA);
    func_020e46bc(arg0 + 0xB0, 4, 0x10, DS_ADDR(func_02064f48), DS_ADDR(func_02064f68));
    DS_FIELD_W(s8, arg0, 0xF2, 0x10);
    DS_FIELD_W(s8, arg0, 0xF3, 0x10);
    DS_FIELD_W(s8, arg0, 0xF4, 0x10);
    DS_FIELD_W(s8, arg0, 0xF5, 9);
    DS_FIELD_W(s16, arg0, 0xF0, 0);
    DS_FIELD_W(s8, arg0, 0xF6, 0);
    DS_FIELD_W(s8, arg0, 0xF7, 0);
    DS_FIELD_W(s8, arg0, 0xF8, 0);
    return arg0;
}
