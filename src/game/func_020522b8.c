/* Converted from lsw2-cpp (func_020522b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020522b8(ds_ptr arg0) {
    ds_ptr base;
    ds_ptr mark;
    ds_ptr coords;
    ds_ptr size;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;

    /* ARM: sub sp, sp, #0x3c; size @ sp+0x24, coords @ sp+0x30. */
    mark = ds_stack_mark();
    base = ds_stack_alloc(0x3C);
    coords = base + 0x30;
    size   = base + 0x24;

    c = DS_FIELD_R(s16, arg0, 4) << 0xC;
    b = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a = DS_FIELD_R(s16, arg0, 0) << 0xC;
    DS_FIELD_W(s32, coords, 0, a);
    DS_FIELD_W(s32, coords, 4, b);
    DS_FIELD_W(s32, coords, 8, c);
    f = DS_FIELD_R(u16, arg0, 0xC) << 0xC;
    e = DS_FIELD_R(u16, arg0, 0xA) << 0xC;
    d = DS_FIELD_R(u16, arg0, 0x8) << 0xC;
    DS_FIELD_W(s32, size, 0, d);
    DS_FIELD_W(s32, size, 4, e);
    DS_FIELD_W(s32, size, 8, f);

    func_02083b14(DS_ADDR(data_021098d0), 0, coords, size,
                  (s32) DS_FIELD_R(u8, arg0, 0xE), (s32) DS_FIELD_R(u8, arg0, 0xF),
                  (s32) DS_FIELD_R(u8, arg0, 0x10), (s32) DS_FIELD_R(u8, arg0, 0x11),
                  (s32) DS_FIELD_R(u8, arg0, 0x12), (s32) DS_FIELD_R(u8, arg0, 0x13),
                  (s32) DS_FIELD_R(u8, arg0, 0x14), (s32) DS_FIELD_R(u8, arg0, 0x15),
                  (s32) DS_FIELD_R(u8, arg0, 0x16));
    ds_stack_restore(mark);
    return 0;
}
