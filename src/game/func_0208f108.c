/* Converted from lsw2-cpp (func_0208f108) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208f108(s32 arg0) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr sp0 = ds_stack_alloc((u32)sizeof(s32));

    game_save_stream_read((s32)sp0, 4);
    func_02085624(arg0, DS_FIELD_R(s32, sp0, 0));
    game_save_stream_read((s32)sp0, 4);
    func_02085638(arg0, DS_FIELD_R(s32, sp0, 0));
    ds_stack_restore(mark);
}
