/* Converted from lsw2-cpp (func_020525f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020525f8(ds_ptr arg0) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp14_va = ds_stack_alloc(12u);
    ds_ptr sp8_va  = ds_stack_alloc(12u);
    s32 *sp14      = DS_PTR(s32, sp14_va);
    s32 *sp8       = DS_PTR(s32, sp8_va);
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    ds_ptr temp_r0;

    a       = (s32) ((u32) (s32) DS_FIELD_R(s16, arg0, 4u) << 12);
    b       = (s32) ((u32) (s32) DS_FIELD_R(s16, arg0, 2u) << 12);
    c       = (s32) ((u32) (s32) DS_FIELD_R(s16, arg0, 0u) << 12);
    sp14[0] = c;
    sp14[1] = b;
    sp14[2] = a;
    d       = (s32) ((u32) DS_FIELD_R(u16, arg0, 0xAu) << 12);
    e       = (s32) ((u32) DS_FIELD_R(u16, arg0, 8u) << 12);
    sp8[0]  = e;
    sp8[1]  = d;
    sp8[2]  = 0;
    temp_r0 = func_0205e80c(0x20u, 3u, 4);
    if (temp_r0 != 0u) {
        func_02063d0c(temp_r0, sp14_va, sp8_va, 1u, (ds_ptr) DS_FIELD_R(u8, arg0, 0xCu),
                      (s32) DS_FIELD_R(u8, arg0, 0xDu));
    }
    ds_stack_restore(sp_mark);
    return 0;
}
