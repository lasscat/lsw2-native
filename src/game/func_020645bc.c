/* Converted from lsw2-cpp (func_020645bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 game_touch_init(ds_ptr arg0_va) {
    u8 *arg0 = (arg0_va != 0u) ? DS_PTR(u8, arg0_va) : NULL;
    ds_ptr sp_mark;
    ds_ptr sp;
    u32 temp_r0;

    temp_r0 = (u32) (*arg0 << 0x1F) >> 0x1F;
    if (temp_r0 != 0) {
        return temp_r0;
    }
    sp_mark = ds_stack_mark();
    sp = ds_stack_alloc(8u);
    if (TP_GetUserInfo(sp) == 0) {
        DS_FIELD_W(u16, sp, 0x0, 0x3B6);
        DS_FIELD_W(u16, sp, 0x2, 0x331);
        DS_FIELD_W(u16, sp, 0x4, 0xE35);
        DS_FIELD_W(u16, sp, 0x6, 0x12E6);
    }
    func_020d33bc(sp);
    *arg0 = (*arg0 & ~1) | 1;
    ds_stack_restore(sp_mark);
    return game_touch_start_auto_sampling(arg0_va);
}
