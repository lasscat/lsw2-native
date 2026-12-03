/* Converted from lsw2-cpp (func_0209d948) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0209d948(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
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
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ffb10));
    func_020534e0(arg0 + 0x28);
    func_020534e0(arg0 + 0x30);
    func_0206549c(arg0 + 0x38);
    func_0206d4d0(arg0 + 0x68, 1, 4, 2, 3);
    DS_FIELD_W(s8, arg0, 0xB6, (s8) arg2);
    DS_FIELD_W(s16, arg0, 0xB8, 0);
    return arg0;
}
