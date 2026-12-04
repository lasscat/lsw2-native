/* Converted from lsw2-cpp (func_020b8e58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b8e58(void) {
    ds_ptr sp_mark;
    ds_ptr sp0_va;
    s32 temp_r5;

    if (DS_FIELD_R(u8, DS_ADDR(data_0210db14), 0xAu) & 0x80u) {
        DS_FIELD_W(u8, DS_ADDR(data_0210db14), 0xBu, 1u);
        return;
    }
    sp_mark = ds_stack_mark();
    sp0_va  = ds_stack_alloc(28u);
    temp_r5 = DS_GLOBAL(s32, data_0210daf0);
    CP_SaveContext(sp0_va);
    do {
    } while (SND_RecvCommandReply(0u) != 0u);
    func_020b3c1c();
    SND_FlushCommand(2u);
    CPi_RestoreContext(sp0_va);
    DS_GLOBAL(s32, data_0210daf0) = temp_r5;
    ds_stack_restore(sp_mark);
}
