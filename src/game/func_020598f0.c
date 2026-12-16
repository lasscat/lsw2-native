/* Converted from lsw2-cpp (func_020598f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020598f0(void) {
    s32 var_r0;
    ds_ptr base = DS_ADDR(data_02102900);

    /* ARM: ldr r0,[data_02102900+0]; cmp r0,#0; ldrne r0,[r0+4]; moveq r0,#0. */
    ds_ptr p = DS_FIELD_R(ds_ptr, base, 0x0);
    if (p != 0) {
        var_r0 = DS_FIELD_R(s32, p, 0x4);
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 4) {
        return;
    }
    game_state_queue_slot_message(base, 0, 0x14, 1, 0);
}
