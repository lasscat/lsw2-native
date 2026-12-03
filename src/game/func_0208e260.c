/* Converted from lsw2-cpp (func_0208e260) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0208e260(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe6d0));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s32, arg0, 8, arg2);
    DS_FIELD_W(s32, arg0, 0xC, arg3);
    DS_FIELD_W(s32, arg0, 0x10, arg4);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s32, arg0, 0x18, 0);
    DS_FIELD_W(s32, arg0, 0x1C, 0);
    DS_FIELD_W(s32, arg0, 0x20, 0);
    DS_FIELD_W(s32, arg0, 0x24, 0);
    func_0206d0d8(arg0 + 0x28, 1);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff524));
    DS_FIELD_W(ds_ptr, arg0, 0x28, DS_ADDR(data_020ff548));
    func_020534e0(arg0 + 0x34);
    func_0206549c(arg0 + 0x3C);
    func_0206d4d0(arg0 + 0x6C, 1, 3, 2, 1);
    func_020e46bc(arg0 + 0x98, 6, 0xC, DS_ADDR(func_02064a34), DS_ADDR(func_0206afa4));
    DS_FIELD_W(s8, arg0, 0xE0, 0);
    DS_FIELD_W(s8, arg0, 0xE1, 0);
    DS_FIELD_W(s8, arg0, 0xE2, 0);
    DS_FIELD_W(s8, arg0, 0xE3, 0);
    DS_FIELD_W(s32, arg0, 0xE4, 0);
    DS_FIELD_W(s32, arg0, 0xE8, 5);
    DS_FIELD_W(s32, arg0, 0xEC, 0);
    DS_FIELD_W(s32, arg0, 0xF0, 0x39);
    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_0206d6cc(arg0 + 0x6C);
    func_0206d7fc(arg0 + 0x6C, 1);
    return arg0;
}
