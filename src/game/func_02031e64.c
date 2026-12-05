/* Converted from lsw2-cpp (func_02031e64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02031e64 (144 bytes).
 * Names and types are inferred from the binary.
 */
void func_02031e64(ds_ptr arg0) {
    ds_ptr sp0;
    ds_ptr stack_mark;
    ds_ptr temp_r4;
    ds_ptr temp_r1;
    s32 temp_r2_2;
    s32 var_r1;
    ds_ptr temp_r2;

    stack_mark = ds_stack_mark();
    sp0 = ds_stack_alloc(0x24);

    if (DS_FIELD_R(s32, arg0, 8) & 0x10) {
        var_r1 = DS_FIELD_R(u8, arg0, 0xAE);
    } else {
        var_r1 = -1;
    }
    if (var_r1 != 0x2A) {
        ds_stack_restore(stack_mark);
        return;
    }
    temp_r2 = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 4), 0x2C);
    if (temp_r2 == 0) {
        ds_stack_restore(stack_mark);
        return;
    }
    temp_r4 = DS_FIELD_R(ds_ptr, arg0, 0xB4);
    DS_FIELD_W(s32, temp_r4, 0, DS_FIELD_R(s32, temp_r4, 0) & ~2);
    temp_r2_2 = ((s32)DS_FIELD_R(u16, temp_r2, 0x30) >> 4) * 2;
    func_020c8244(sp0,
                  DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)temp_r2_2 * 2),
                  DS_FIELD_R(s16, DS_ADDR(data_020f88c4), ((u32)temp_r2_2 + 1) * 2));
    temp_r1 = (ds_ptr)((u32)temp_r4 + 0x28);
    func_020c8260(sp0, temp_r1, temp_r1);
    ds_stack_restore(stack_mark);
}
