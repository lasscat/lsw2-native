/* Converted from lsw2-cpp (func_02077d04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02077d04(ds_ptr arg0, s32 arg1) {
    ds_ptr sp8_va;
    ds_ptr mark;
    ds_ptr temp_r1;
    ds_ptr temp_r1_2;
    ds_ptr temp_r3;
    ds_ptr temp_r3_2;

    func_020660e4(arg0 + 0xA0, 0, 0x14, 0x1E, 0);
    func_020660e4(arg0 + 0xA0, 0, 0x15, 0x1E, 0);
    func_020660e4(arg0 + 0xA0, 0, 0x16, 0x1E, 0);
    func_020660e4(arg0 + 0xA0, 0, 0x17, 0x1E, 0);
    func_020660e4(arg0 + 0xA0, 0, 0x18, 0x1E, 0);
    func_020660e4(arg0 + 0xA0, 0, 0x19, 0x1E, 0);
    func_020660e4(arg0 + 0xA0, 0, 0x1A, 0x1E, 0);
    if (arg1 != 0) {
        mark   = ds_stack_mark();
        sp8_va = ds_stack_alloc(32);
        func_02066c80(sp8_va, arg1);
        func_0206574c(arg0 + 0xA0, 0xC, -1);
        func_02065be8(arg0 + 0xA0, 0x61, 0x80, 0xA1, sp8_va, 1);
        temp_r3                        = DS_FIELD_R(ds_ptr, arg0, 0xEC);
        DS_FIELD_W(s32, temp_r3, 8, DS_FIELD_R(s32, temp_r3, 8) | 1);
        temp_r3_2                      = DS_FIELD_R(ds_ptr, arg0, 0xF0);
        DS_FIELD_W(s32, temp_r3_2, 8, DS_FIELD_R(s32, temp_r3_2, 8) | 1);
        func_0207a7d8(arg0, arg1);
        ds_stack_restore(mark);
        return;
    }
    temp_r1                        = DS_FIELD_R(ds_ptr, arg0, 0xEC);
    DS_FIELD_W(s32, temp_r1, 8, DS_FIELD_R(s32, temp_r1, 8) & ~1);
    temp_r1_2                      = DS_FIELD_R(ds_ptr, arg0, 0xF0);
    DS_FIELD_W(s32, temp_r1_2, 8, DS_FIELD_R(s32, temp_r1_2, 8) & ~1);
}
