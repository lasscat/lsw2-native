/* Converted from lsw2-cpp (func_02047008) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* ARM frame: sp+0 = c, sp+4 = a, sp+8 = b (each s32, written by
 * func_02007f24 from the f64 constants 1.55 / 1.4 / 1.55). */

void func_02047008(ds_ptr obj_va, s32 arg1) {
    if (arg1 == 0) {
        return;
    }

    ds_ptr mark = ds_stack_mark();
    ds_ptr locals = ds_stack_alloc(12);
    ds_ptr c_va = locals;
    ds_ptr a_va = (ds_ptr)((u32)locals + 4u);
    ds_ptr b_va = (ds_ptr)((u32)locals + 8u);

    DS_FIELD_W(u8, obj_va, 0x1b, 0u);

    u8 kind = DS_FIELD_R(u8, obj_va, 0x16);
    if (kind == 14u || kind == 8u) {
        ds_ptr inner = DS_FIELD_R(ds_ptr, obj_va, 0x4);
        DS_FIELD_W(u8, inner, 0x40, 0u);

        func_02007f24(a_va, 1.4);   /* 0x3ff6666666666666 */
        func_02007f24(b_va, 1.55);  /* 0x3ff8cccccccccccd */

        s32 a = DS_FIELD_R(s32, a_va, 0);
        s32 b = DS_FIELD_R(s32, b_va, 0);
        /* smull/adc + lsr #12/orr <<20 == ((s64)b * a + 0x800) >> 12.
         * No non-ARM `if (pb)` branch: the unconditional store is at 0x60. */
        DS_FIELD_W(s32, inner, 0x64,
                   (s32)(((s64)b * (s64)a + 0x800) >> 12));
        DS_FIELD_W(u8, obj_va, 0xd, 1u);
    } else {
        func_02007f24(c_va, 1.55);  /* 0x3ff8cccccccccccd */
        ds_ptr inner = DS_FIELD_R(ds_ptr, obj_va, 0x4);
        DS_FIELD_W(s32, inner, 0x64, DS_FIELD_R(s32, c_va, 0));
    }

    ds_stack_restore(mark);
}
