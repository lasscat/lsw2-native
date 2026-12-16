/* Converted from lsw2-cpp (func_02059e64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_input_update_record(ds_ptr arg0, s32 arg1) {
    if (DS_FIELD_R(u8, arg0, 8) != 0) {
        func_02059e4c(arg0);
        return;
    }
    /* keep the previous mask, then rebuild the current one from zero */
    DS_FIELD_W(u16, arg0, 2, DS_FIELD_R(u16, arg0, 0));
    DS_FIELD_W(u16, arg0, 0, 0);
    DS_FIELD_R(u16, arg0, 0) |= (u16) arg1;
    /* bits that appeared / disappeared compared to the previous mask */
    DS_FIELD_W(u16, arg0, 4, DS_FIELD_R(u16, arg0, 0) & (DS_FIELD_R(u16, arg0, 0) ^ DS_FIELD_R(u16, arg0, 2)));
    DS_FIELD_W(u16, arg0, 6, DS_FIELD_R(u16, arg0, 2) & (DS_FIELD_R(u16, arg0, 0) ^ DS_FIELD_R(u16, arg0, 2)));
}
