/* Converted from lsw2-cpp (func_020ba8d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020ba8d0 (120 bytes).
 * Names and types are inferred from the binary.
 */

void func_020ba8d0(s32 arg0) {
    ds_ptr sp0;
    ds_ptr var_r4;
    s32 var_r1;
    ds_ptr mark;

    mark = ds_stack_mark();
    sp0 = ds_stack_alloc(12);
    if (arg0 == 0xFFFF) {
        ds_stack_restore(mark);
        return;
    }
    var_r4 = DS_ADDR(data_0210e0b4);
    var_r1 = 0x1F;
loop_3:
    if (DS_FIELD_R(u8, var_r4, 2) == 0xFF) {
        s32 result;
        DS_FIELD_W(u16, var_r4, 0, arg0);
        func_020b8ecc(sp0);
        result = func_020ba9f0((u16)arg0, *DS_PTR(ds_vec3, sp0));
        ds_stack_restore(mark);
        DS_FIELD_W(u8, var_r4, 2, result);
        return;
    }
    var_r4 -= 4;
    var_r1 -= 1;
    if (var_r1 < 0) {
        ds_stack_restore(mark);
        return;
    }
    goto loop_3;
}
