/* Converted from lsw2-cpp (func_0206ae4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206ae4c(ds_ptr arg0) {
    if ((DS_FIELD_R(u8, arg0, 7) == 0) && (DS_FIELD_R(u8, arg0, 6) == 0) && (DS_FIELD_R(u8, arg0, 8) == 0)) {
        return;
    }
    DS_FIELD_W(u8, arg0, 6, 0U);
    DS_FIELD_W(u8, arg0, 7, 0U);
    DS_FIELD_W(u8, arg0, 8, 0U);
    game_state_queue_slot_message(DS_ADDR(data_02102900), 0, 0x13, 0);
    DS_FIELD_W(s16, arg0, 0xA, 0);
    DS_FIELD_W(s16, arg0, 0xC, 0);
    DS_FIELD_W(s16, arg0, 0xE, 0xFF);
    DS_FIELD_W(s16, arg0, 0x10, 0xBF);
    func_0206af28(arg0);
    func_02053f44(DS_ADDR(data_02101b78), 0x200);
}
