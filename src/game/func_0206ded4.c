/* Converted from lsw2-cpp (func_0206ded4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206ded4(ds_ptr arg0) {
    ds_ptr obj;
    u32 i;

    func_02067c68(arg0 + 0x2C);
    game_display_clear_control_bits(DS_ADDR(data_02101b78), 0x400);
    func_02053f44(DS_ADDR(data_02101b78), 0x200);
    func_02053f24(DS_ADDR(data_02101b78), 0);
    GX_SetBankForBG(DS_FIELD_R(s32, DS_ADDR(data_02104d18), 4));
    GX_SetBankForSubBG(DS_FIELD_R(s32, DS_ADDR(data_02104d18), 0));
    DS_FIELD_W(u16, 0x05000400u, 0, (u16)DS_FIELD_R(u32, arg0, 0x40));
    for (i = 0; i < 4; i++) {
        obj = DS_PTR(ds_ptr, DS_ADDR(data_0210930c))[0x13 + i];
        if (obj != 0 && (DS_FIELD_R(u32, obj, 8) & 1) == 1) {
            DS_FIELD_W(u8, obj, 0x5D6, 0);
            DS_FIELD_R(u16, obj, 0x1A8) &= ~0x10;
            if (DS_FIELD_R(u8, obj, 0x6BE) < 10) {
                DS_FIELD_W(u8, obj, 0x6BE, 10);
            }
        }
    }
    if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 4) == 0) {
        game_state_queue_slot_message(DS_ADDR(data_02102900), 0, 0x13, 0);
    } else {
        game_display_clear_control_bits(DS_ADDR(data_02101b78), 0x200);
    }
    game_state_push_slot(0);
    {
        ds_ptr flag = DS_ADDR(data_02107944);
        u8 val = DS_FIELD_R(u8, flag, 0);

        if (val != 0) {
            func_020675d8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                          val);
            DS_FIELD_W(u8, flag, 0, 0);
        }
    }
    game_state_pop_slot();
    DS_FIELD_W(u32, DS_ADDR(data_02104d18), 4, 0);
    DS_FIELD_W(u32, DS_ADDR(data_02104d18), 0, 0);
    if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 7) != 0) {
        func_0208d478(DS_ADDR(data_021093a0), 1);
    } else if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 8) != 0) {
        func_0208d478(DS_ADDR(data_021093a0), 2);
    } else if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 5) != 0) {
        func_0208d478(DS_ADDR(data_021093a0), 0);
    }
}
