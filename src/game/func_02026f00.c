/* Converted from lsw2-cpp (func_02026f00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02026f00(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr sp0_va;
    ds_ptr temp_r4;
    s32 temp_r2_2;
    s32 var_r1;
    ds_ptr temp_r1;
    ds_ptr p;
    s16 v1, v2;

    /* ARM: sub sp, sp, #0x24 -> 36-byte buffer passed as a DS address. */
    mark = ds_stack_mark();
    sp0_va = ds_stack_alloc(0x24u);

    if (DS_FIELD_R(s32, arg0, 8) & 0x10) {
        var_r1 = DS_FIELD_R(u8, arg0, 0xAE);
    } else {
        var_r1 = -1;
    }
    if (var_r1 != 3) {
        ds_stack_restore(mark);
        return;
    }
    temp_r4 = DS_FIELD_R(ds_ptr, arg0, 0xB4);
    p       = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 4), 0x2C);
    DS_FIELD_W(s32, temp_r4, 0, DS_FIELD_R(s32, temp_r4, 0) & ~2);
    temp_r2_2 = ((s32) DS_FIELD_R(u16, p, 0x220) >> 4) * 2;
    /* lsl ip,r2,#1 / ldrsh r1,[r3,ip]; lsl r2,r1,#1 / ldrsh r2,[r3,r2] */
    v1 = DS_FIELD_R(s16, (u32) DS_ADDR(data_020f88c4) + (u32) (temp_r2_2 * 2), 0);
    v2 = DS_FIELD_R(s16, (u32) DS_ADDR(data_020f88c4) + (u32) ((temp_r2_2 + 1) * 2), 0);
    func_020c8228(sp0_va, v1, v2);
    temp_r1 = (ds_ptr) ((u32) temp_r4 + 0x28); /* add r1, r4, #0x28 */
    func_020c8260(sp0_va, temp_r1, temp_r1);
    ds_stack_restore(mark);
}
