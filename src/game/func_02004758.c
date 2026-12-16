/* Converted from lsw2-cpp (func_02004758) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02004758(ds_ptr arg0) {
    u8 temp_r1;
    u8 temp_r1_2;
    ds_ptr temp_r2;

    temp_r1 = DS_FIELD_R(u8, arg0, 0x6C4);
    if (temp_r1 & 1) {
        return;
    }
    if (temp_r1 & 4) {
        return;
    }
    temp_r1_2 = DS_FIELD_R(u8, arg0, 0x6C3);
    if ((temp_r1_2 != 0x26) && (temp_r1_2 != 0x27) && (DS_FIELD_R(u8, arg0, 0x4E4) != 0)) {
        temp_r2 = DS_FIELD_R(ds_ptr, arg0, 0x298);
        if (temp_r2 != 0u) {
            if (DS_FIELD_R(u16, temp_r2, 0xAE) != 0xD) {
                return;
            }
            if ((((u32)DS_FIELD_R(u16, temp_r2, 0x7A) << 0x1E) >> 0x1F) != 1) {
                return;
            }
            game_actor_clear_slot_flag((s32)arg0, 5);
            game_actor_clear_slot_flag((s32)arg0, 4);
            func_020045c8(arg0);
        }
    }
}
