/* Converted from lsw2-cpp (func_02052420) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02052420(ds_ptr arg0) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr coords = ds_stack_alloc(0xCu);
    ds_ptr size = ds_stack_alloc(0xCu);
    s32 a;
    s32 b;
    s32 c;
    s32 u;
    s32 v;

    c         = DS_FIELD_R(s16, arg0, 0x4) << 0xC;
    b         = DS_FIELD_R(s16, arg0, 0x2) << 0xC;
    a         = DS_FIELD_R(s16, arg0, 0x0) << 0xC;
    DS_FIELD_W(s32, coords, 0x0, a);
    DS_FIELD_W(s32, coords, 0x4, b);
    DS_FIELD_W(s32, coords, 0x8, c);
    u         = DS_FIELD_R(u16, arg0, 0x8) << 0xC;
    v         = DS_FIELD_R(u16, arg0, 0xA) << 0xC;
    DS_FIELD_W(s32, size, 0x0, u);
    DS_FIELD_W(s32, size, 0x4, v);
    DS_FIELD_W(s32, size, 0x8, u);
    func_02083b14(DS_ADDR(data_021098d0), 2, coords, size, (s32) DS_FIELD_R(u8, arg0, 0xC), (s32) DS_FIELD_R(u8, arg0, 0xD),
                  (s32) DS_FIELD_R(u8, arg0, 0xE), (s32) DS_FIELD_R(u8, arg0, 0xF), (s32) DS_FIELD_R(u8, arg0, 0x10),
                  (s32) DS_FIELD_R(u8, arg0, 0x11), (s32) DS_FIELD_R(u8, arg0, 0x12), (s32) DS_FIELD_R(u8, arg0, 0x13),
                  (s32) DS_FIELD_R(u8, arg0, 0x14));
    ds_stack_restore(mark);
    return 0;
}
