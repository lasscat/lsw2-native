/* Converted from lsw2-cpp (func_020524d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020524d4(ds_ptr arg0) {
    ds_ptr base;
    ds_ptr mark;
    ds_ptr sp1C;
    ds_ptr sp8;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    ds_ptr temp_r0;

    /* ARM: sub sp, sp, #0x20 - sp8 at sp+0x08, sp1C at sp+0x14. */
    mark = ds_stack_mark();
    base = ds_stack_alloc(0x20);
    sp8  = base + 0x08;
    sp1C = base + 0x14;

    c = DS_FIELD_R(s16, arg0, 4) << 0xC;
    b = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a = DS_FIELD_R(s16, arg0, 0) << 0xC;
    DS_FIELD_W(s32, sp1C, 0, a);
    DS_FIELD_W(s32, sp1C, 4, b);
    DS_FIELD_W(s32, sp1C, 8, c);
    f = DS_FIELD_R(u16, arg0, 0xC) << 0xC;
    e = DS_FIELD_R(u16, arg0, 0xA) << 0xC;
    d = DS_FIELD_R(u16, arg0, 0x8) << 0xC;
    DS_FIELD_W(s32, sp8, 0, d);
    DS_FIELD_W(s32, sp8, 4, e);
    DS_FIELD_W(s32, sp8, 8, f);

    temp_r0 = func_0205e80c(0x20, 3, 4);
    if (temp_r0 != 0) {
        func_02063d0c(temp_r0, sp1C, sp8, 2, (s32) DS_FIELD_R(u8, arg0, 0xE), (s32) DS_FIELD_R(u8, arg0, 0xF));
    }
    ds_stack_restore(mark);
    return 0;
}
