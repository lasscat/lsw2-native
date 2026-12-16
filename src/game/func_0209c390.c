/* Converted from lsw2-cpp (func_0209c390) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209c390(ds_ptr arg0) {
    if ((game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x200, 4) != 0) && (DS_FIELD_R(u8, arg0, 0x28) != 0)) {
        func_0209c41c(arg0);
        func_0209c4b4(arg0);
        DS_FIELD_W(u8, arg0, 0x28, (u8) (DS_FIELD_R(u8, arg0, 0x28) - 1));
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x100, 4) == 0) {
        return;
    }
    if ((u32) DS_FIELD_R(u8, arg0, 0x28) >= 2U) {
        return;
    }
    func_0209c41c(arg0);
    func_0209c4cc(arg0);
    DS_FIELD_W(u8, arg0, 0x28, (u8) (DS_FIELD_R(u8, arg0, 0x28) + 1));
}
