/* Converted from lsw2-cpp (func_020ab574) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ab574(ds_ptr arg0, s32 arg1, s32 arg2) {
    if (func_0201c9e8(arg1) == 0) {
        return arg1;
    }
    func_020ab614(arg0, arg0 + 8);
    const ds_ptr result = func_020abe14(DS_ADDR(data_0210a0b4), DS_FIELD_R(s32, arg0, 0xC), arg1);
    DS_FIELD_W(s32, arg0, 8, result);
    func_02064f6c(result);
    DS_FIELD_W(u16, arg0, 0x14, (u16) (DS_FIELD_R(u16, arg0, 0x14) | 2));
    func_020abc14(DS_ADDR(data_0210a07c), DS_FIELD_R(u16, arg0, 0x10));
    if ((arg2 != 0) && (func_0201c814(DS_FIELD_R(s32, arg0, 8) + 0x14) == 0)) {
        func_0201c8a0(DS_FIELD_R(s32, arg0, 8) + 0x14, arg0);
    }
    return DS_FIELD_R(s32, arg0, 8) + 0x14;
}
