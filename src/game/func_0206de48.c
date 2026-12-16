/* Converted from lsw2-cpp (func_0206de48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206de48(ds_ptr arg0_va) {
    s32 *arg0 = DS_PTR(s32, arg0_va);
    if (arg0[15] > 0) {
        arg0[15] = arg0[15] - 1;
        return;
    }
    arg0[13] = arg0[13] + 7;
    if (func_0206e098(arg0_va) == 0) {
        return;
    }
    func_02067c68(arg0_va + 0x2Cu);
    game_display_clear_control_bits(DS_ADDR(data_02101b78), 0x400);
    game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
    DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x84, 1);
}
