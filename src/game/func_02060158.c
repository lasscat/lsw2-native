/* Converted from lsw2-cpp (func_02060158) for lsw2-native (32-bit NDS Virtual Arena). */
#include <stdarg.h>
#include "ds_compat.h"
#include "game_protos.h"

void game_state_queue_slot_message(s32 a0, s32 a1, s32 a2, s32 a3, ...) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr args_va = 0u;

    if (a3 > 0) {
        u32 count = (u32) a3;
        s32 *buf;
        va_list ap;
        u32 i;

        args_va = ds_stack_alloc(count * 4u);
        buf     = DS_PTR(s32, args_va);
        va_start(ap, a3);
        for (i = 0u; i < count; i++) {
            buf[i] = va_arg(ap, s32);
        }
        va_end(ap);
    }
    func_02060084((ds_ptr) (u32) a0, a1, a2, a3, args_va);
    ds_stack_restore(sp_mark);
}
