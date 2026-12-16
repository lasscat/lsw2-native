/* Converted from lsw2-cpp (func_0206ebe8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206ebe8(ds_ptr arg0) {
    ds_ptr mark    = ds_stack_mark();
    ds_ptr sp14_va = ds_stack_alloc((u32) sizeof(s32));
    ds_ptr sp10_va = ds_stack_alloc((u32) sizeof(s32));
    s32 temp_r5;

    func_0205365c(arg0 + 0x28, 0);
    func_0206574c(arg0 + 0x38, 6, -2);
    *DS_PTR(s32, sp14_va) = game_text_decode_string(DS_FIELD_R(u16, DS_ADDR(data_020fe978), (u32)DS_FIELD_R(s32, arg0, 0x6C) << 1));
    temp_r5 = func_020659ec(arg0 + 0x38, 0x29, 0x7F, 0x1F, 0xA8, 0x26, sp14_va, 1);
    *DS_PTR(s32, sp10_va) = game_text_decode_string(0x88U);
    func_0206574c(arg0 + 0x38, 0, -2);
    func_020659ec(arg0 + 0x38, temp_r5, 0x7F, 0x98, 0xF0, 0x28, sp10_va, 1);
    ds_stack_restore(mark);
}
