/* Converted from lsw2-cpp (func_0205b3cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205b3cc(s32 arg0, s32 arg1) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr slots = ds_stack_alloc(0xc);
    ds_ptr sp8_va = slots + 0x8;
    ds_ptr sp4_va = slots + 0x4;
    ds_ptr sp0_va = slots + 0x0;
    s32 sp8;

    func_0205af6c(sp8_va, arg0, arg1);
    sp8 = DS_FIELD_R(s32, sp8_va, 0);
    if (sp8 == arg0 + 4) {
        ds_stack_restore(mark);
        return 0;
    }
    DS_FIELD_W(s32, sp0_va, 0, sp8);
    func_0205b488(sp4_va, arg0, sp8);
    ds_stack_restore(mark);
    return 1;
}
