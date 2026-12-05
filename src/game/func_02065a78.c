/* Converted from lsw2-cpp (func_02065a78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02065a78(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, ds_ptr arg5_va, s32 arg6) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr cursor = ds_stack_alloc(sizeof(ds_ptr));
    ds_ptr remaining = ds_stack_alloc(sizeof(s32));
    *DS_PTR(ds_ptr, cursor) = arg5_va;
    *DS_PTR(s32, remaining) = 0x7FFFFFFF;
    while (DS_FIELD_R(u8, *DS_PTR(ds_ptr, cursor), 0u) != 0u) {
        arg1 = func_02065af8(arg0, arg1, arg2, arg3, arg4, cursor, arg6, remaining);
        arg3 += DS_FIELD_R(s32, arg0, 0x18u);
    }
    ds_stack_restore(mark);
    return arg1;
}
