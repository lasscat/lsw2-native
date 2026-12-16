/* Converted from lsw2-cpp (func_020516f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020516f0(ds_ptr arg0, u8 arg1, u8 arg2) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr sp8;
    s32 a;
    s32 b;
    s32 c;

    /* Mirror the ARM sub sp, #0x14 frame in DS scratch: sp8 lives at frame+8. */
    mark  = ds_stack_mark();
    frame = ds_stack_alloc(0x14);
    sp8   = (ds_ptr) ((u32) frame + 0x8);

    c      = DS_FIELD_R(s16, arg0, 4) << 0xC;
    b      = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a      = DS_FIELD_R(s16, arg0, 0) << 0xC;
    DS_FIELD_W(s32, sp8, 0, a);
    DS_FIELD_W(s32, sp8, 4, b);
    DS_FIELD_W(s32, sp8, 8, c);
    if (DS_FIELD_R(u8, arg0, 9) != 0) {
        func_020aa91c(game_camera_get(), sp8, 3, DS_FIELD_R(u8, arg0, 8), (s32) arg1, (s32) arg2);
    } else {
        func_020aa91c(game_camera_get(), sp8, 2, DS_FIELD_R(u8, arg0, 8), (s32) arg1, (s32) arg2);
    }
    ds_stack_restore(mark);
    return 0;
}
