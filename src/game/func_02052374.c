/* Converted from lsw2-cpp (func_02052374) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02052374(ds_ptr arg0) {
    ds_ptr mark      = ds_stack_mark();
    ds_ptr coords_va = ds_stack_alloc((u32) (3 * sizeof(s32)));
    ds_ptr size_va   = ds_stack_alloc((u32) (3 * sizeof(s32)));
    s32 *coords      = DS_PTR(s32, coords_va);
    s32 *size        = DS_PTR(s32, size_va);
    s32 a;
    s32 b;
    s32 c;
    s32 u;

    c         = DS_FIELD_R(s16, arg0, 4) << 0xC;
    b         = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a         = DS_FIELD_R(s16, arg0, 0) << 0xC;
    coords[0] = a;
    coords[1] = b;
    coords[2] = c;
    u         = DS_FIELD_R(u16, arg0, 8) << 0xC;
    size[0]   = u;
    size[1]   = u;
    size[2]   = u;
    func_02083b14(DS_ADDR(data_021098d0), 1, coords_va, size_va, (s32) DS_FIELD_R(u8, arg0, 0xA), (s32) DS_FIELD_R(u8, arg0, 0xB),
                  (s32) DS_FIELD_R(u8, arg0, 0xC), (s32) DS_FIELD_R(u8, arg0, 0xD), (s32) DS_FIELD_R(u8, arg0, 0xE),
                  (s32) DS_FIELD_R(u8, arg0, 0xF), (s32) DS_FIELD_R(u8, arg0, 0x10), (s32) DS_FIELD_R(u8, arg0, 0x11),
                  (s32) DS_FIELD_R(u8, arg0, 0x12));
    ds_stack_restore(mark);
    return 0;
}
