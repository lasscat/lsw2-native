/* Converted from lsw2-cpp (func_02026f88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02026f88(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr sp0_va;
    ds_ptr temp_r5;
    ds_ptr temp_r4;
    s32 temp_r1_2;
    s32 temp_r2;
    u16 temp_r1;
    s32 var_r0;

    if (DS_FIELD_R(s32, arg0, 8) & 0x10) {
        var_r0 = DS_FIELD_R(u8, arg0, 0xAE);
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 2) {
        return;
    }
    mark    = ds_stack_mark();
    sp0_va  = ds_stack_alloc(0x24);
    temp_r4 = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 4), 0x2C);
    temp_r5 = DS_FIELD_R(ds_ptr, arg0, 0xB4);
    DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) | 0x40));
    DS_FIELD_W(s32, temp_r5, 0, DS_FIELD_R(s32, temp_r5, 0) & (s32)~2);
    temp_r2 = ((s32) DS_FIELD_R(u16, temp_r4, 0x220) >> 4) * 2;
    func_020c8244((u32)temp_r5 + 0x28u,
                  DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(temp_r2 * 2)),
                  DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)((temp_r2 + 1) * 2)));
    temp_r1 = DS_FIELD_R(u16, temp_r4, 0x224);
    if ((s16) temp_r1 != 0) {
        temp_r1_2 = ((s32) temp_r1 >> 4) * 2;
        func_020c8228(sp0_va,
                      DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(temp_r1_2 * 2)),
                      DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)((temp_r1_2 + 1) * 2)));
        func_020c8260(sp0_va, (u32)temp_r5 + 0x28u, (u32)temp_r5 + 0x28u);
    }
    DS_ICALL(DS_FIELD_R(ds_ptr, arg0, 0xEC), void (*)(ds_ptr), DS_FIELD_R(ds_ptr, arg0, 0xB4));
    ds_stack_restore(mark);
}
