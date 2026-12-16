/* Converted from lsw2-cpp (func_0206962c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206962c(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0x2A) != 0) {
        DS_FIELD_W(u8, arg0, 0x2A, 0);
        if (DS_FIELD_R(u8, arg0, 0x28) != 0) {
            if (func_02069d4c(arg0, DS_FIELD_R(s32, arg0, 0x1C)) != 0) {
                return;
            }
            game_dialog_open(DS_ADDR(data_02102900), 1, 0x24, -1, 5, 0);
            return;
        }
        if (game_save_activate_slot(arg0, DS_FIELD_R(s32, arg0, 0x1C)) != 0) {
            return;
        }
        game_dialog_open(DS_ADDR(data_02102900), 1, 0x23, -1, 5, 0);
        return;
    }
    if (DS_FIELD_R(u8, arg0, 0x29) != 0) {
        return;
    }
    func_020696f0(arg0);
}
