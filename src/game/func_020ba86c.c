/* Converted from lsw2-cpp (func_020ba86c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_020ba86c(s32 a0) {
    ds_ptr sp_mark;
    ds_ptr buf_va;
    u8 result;

    if (a0 == 0xffff) {
        return 0;
    }
    sp_mark = ds_stack_mark();
    buf_va = ds_stack_alloc(0x24u);
    func_020ba778((s32)((u32)DS_FIELD_R(s32, DS_ADDR(data_0210db84), 0x7c) + (u32)a0 * 0x24u), 0);
    game_audio_read_archive(buf_va, 0x24);
    result = (DS_FIELD_R(u8, buf_va, 5) & 0x10u) ? 1u : 0u;
    ds_stack_restore(sp_mark);
    return result;
}
