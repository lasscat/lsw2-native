/* Converted from lsw2-cpp (func_020afcbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020afcbc(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr name = ds_stack_alloc(0x16u);
    ds_ptr info = ds_stack_alloc(0x50u);
    u16 nick_len;

    OS_GetOwnerInfo(info);
    nick_len = DS_FIELD_R(u16, info, 0x18);
    DS_FIELD_W(u8, name, 0x0,
               (u8) ((DS_FIELD_R(u8, name, 0x0) & ~0xFu) | (DS_FIELD_R(u8, info, 0x1) & 0x0Fu)));
    DS_FIELD_W(u8, name, 0x1, nick_len);
    MI_CpuCopy8(info + 0x4, name + 0x2, (u32) nick_len * 2u);
    func_0205e624(DS_ADDR(data_0210da88), 0, 0xE);
    DS_FIELD_W(ds_ptr, DS_ADDR(data_0210da80), 0x4, func_0205e838(0xB100));
    if (func_020dc470(DS_FIELD_R(ds_ptr, DS_ADDR(data_0210da80), 0x4), name, arg0, arg1, 2) != 0) {
        OS_Terminate();
    }
    MB_SetParentCommParam(0x100, 3);
    MB_CommSetParentStateCallback((s32) DS_ADDR(func_020af9a0));
    func_020afcac(1);
    ds_stack_restore(mark);
}
