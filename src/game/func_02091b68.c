/* Converted from lsw2-cpp (func_02091b68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_party_clear_slot(s32 arg0, s32 arg1) {
    /* add r3,r0,r1,lsl#2 -> entry ds_ptr; cast to u32 before the shift. */
    ds_ptr entry = (ds_ptr)((u32)arg0 + ((u32)arg1 << 2));
    ds_ptr obj = DS_FIELD_R(u32, entry, 0x4c);

    DS_FIELD_W(u32, obj, 0x8, DS_FIELD_R(u32, obj, 0x8) | 2u);
    DS_FIELD_W(u32, entry, 0x4c, 0u);
}
