/* Converted from lsw2-cpp (func_0205eb98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_state_clear_substate(ds_ptr arg0) {
    ds_ptr temp_r0;
    ds_ptr vtbl;
    ds_ptr slot;

    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x24);
    if (temp_r0 != 0) {
        if (temp_r0 != 0) {
            vtbl = DS_FIELD_R(ds_ptr, temp_r0, 0);
            slot = DS_FIELD_R(ds_ptr, vtbl, 4);
            DS_ICALL(slot, void (*)(ds_ptr), temp_r0);
        }
        DS_FIELD_W(ds_ptr, arg0, 0x24, 0);
    }
    DS_FIELD_W(s32, arg0, 0x20, (s32) (DS_FIELD_R(s32, arg0, 0x20) & ~2));
}
