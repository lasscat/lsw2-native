/* Converted from lsw2-cpp (func_0209c4b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209c4b4(s32 arg0) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr sp0 = ds_stack_alloc((u32)sizeof(s32));

    DS_FIELD_W(s32, sp0, 0, 1);
    func_0209bef4(arg0, sp0);
    ds_stack_restore(mark);
}
