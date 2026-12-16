/* Converted from lsw2-cpp (func_0206adbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206adbc(ds_ptr arg0) {
    if ((game_save_is_extra_enabled(DS_ADDR(data_02104d90), 4) != 0) && (DS_FIELD_R(u8, arg0, 7) != 0)) {
        if (DS_FIELD_R(u8, arg0, 8) == 0) {
            return;
        }
    }
    DS_FIELD_W(s8, arg0, 6, 1);
    DS_FIELD_W(u8, arg0, 8, 1U);
    game_state_queue_slot_message(DS_ADDR(data_02102900), 0, 0x12, 0);
    DS_FIELD_W(s16, arg0, 0xA, 0);
    DS_FIELD_W(s16, arg0, 0xC, 0);
    DS_FIELD_W(s16, arg0, 0xE, 0xFF);
    DS_FIELD_W(s16, arg0, 0x10, 0xBF);
    DS_FIELD_W(u8, arg0, 7, 1U);
    game_display_clear_control_bits(DS_ADDR(data_02101b78), 0x200);
}
