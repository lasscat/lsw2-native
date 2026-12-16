/* Converted from lsw2-cpp (func_020b8f70) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b8f70 (52 bytes).
 * Names and types are inferred from the binary.
 */
s32 game_audio_play_sfx(s32 arg0, s32 arg1) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp4_va = ds_stack_alloc(12u);
    ds_vec3 sp4;
    s32 ret;

    func_020b8ecc(sp4_va);
    sp4 = *DS_PTR(ds_vec3, sp4_va);
    ret = func_020b8fa4(arg0, sp4, arg1);
    ds_stack_restore(sp_mark);
    return ret;
}
