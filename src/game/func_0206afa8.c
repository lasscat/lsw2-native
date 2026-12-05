/* Converted from lsw2-cpp (func_0206afa8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0206afa8(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_r1;
    ds_ptr global_ptr;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe77c));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s16, arg0, 8, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe85c));
    DS_FIELD_W(s32, arg0, 0xC, arg2);
    DS_FIELD_W(s32, arg0, 0x10, arg3);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s32, arg0, 0x18, 0);
    DS_FIELD_W(s32, arg0, 0x1C, 0);
    DS_FIELD_W(s32, arg0, 0x20, 0);
    DS_FIELD_W(s32, arg0, 0x24, 3);
    func_020e46bc(arg0 + 0x28, 3, 0xC, DS_ADDR(func_02064a34), DS_ADDR(func_0206afa4));
    var_r1                      = 0;
    DS_FIELD_W(s8, arg0, 0x4C, 0);
    DS_FIELD_W(s8, arg0, 0x4D, 0);
    // ARM: ldr r0, .L_0206b068; ldr r0, [r0,#0]; cmp r0,#0; ldrne r1,[r0,#4]
    global_ptr = DS_GLOBAL(ds_ptr, data_02102900);
    if (global_ptr != 0u) {
        var_r1 = DS_FIELD_R(s32, global_ptr, 4);
    }
    if (var_r1 == 4) {
        DS_FIELD_W(s8, arg0, 0x4C, 1);
        DS_FIELD_W(s32, arg0, 0x24, (s32) (DS_FIELD_R(s32, arg0, 0x24) - 1));
    }
    func_0206b3e4(arg0, 1);
    return arg0;
}
