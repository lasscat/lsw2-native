/* Converted from lsw2-cpp (func_020591b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020591b8 (108 bytes).
 * Names and types are inferred from the binary.
 */
void func_020591b8(s32 arg0, ds_ptr arg1) {
    ds_ptr mark;
    ds_ptr sp0;
    u16 temp_r5;
    s32 temp_r0;

    mark = ds_stack_mark();
    sp0 = ds_stack_alloc(0xc);
    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == 0) {
        ds_stack_restore(mark);
        return;
    }
    temp_r5 = DS_FIELD_R(u16, DS_ADDR(data_020f7290),
                          (u32)DS_FIELD_R(u8, arg1, 3) * 2u);
    func_0201c7a0(sp0, (ds_ptr)((u32)DS_FIELD_R(s32, temp_r0, 0xE0) + 0x14u));
    func_0201c858(sp0, DS_FIELD_R(u8, arg1, 2), temp_r5);
    func_0201c8a0(sp0, temp_r0 + 0xD8);
    ds_stack_restore(mark);
}
