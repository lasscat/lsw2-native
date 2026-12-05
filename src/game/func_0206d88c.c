/* Converted from lsw2-cpp (func_0206d88c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0206d88c(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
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
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe8c8));
    // ARM: ldr r0, .L_0206d900; ldr r1, [r0, #0x0] -> pass word at data_027e02a4.
    func_0206d4d0(arg0 + 0x28, DS_FIELD_R(s32, DS_ADDR(data_027e02a4), 0), 1, 2, 3);
    return arg0;
}
