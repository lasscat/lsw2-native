/* Converted from lsw2-cpp (func_0208fa1c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208fa1c(ds_ptr arg0, s8 arg1, s8 arg2, s16 arg3) {
    DS_FIELD_W(s16, (arg0 + (DS_FIELD_R(u8, arg0, 0x47C) * 4)), 0x47E, arg3);
    DS_FIELD_W(s8, (arg0 + (DS_FIELD_R(u8, arg0, 0x47C) * 4)), 0x480, arg1);
    DS_FIELD_W(s8, (arg0 + (DS_FIELD_R(u8, arg0, 0x47C) * 4)), 0x481, arg2);
    DS_FIELD_W(u8, arg0, 0x47C, (u8) (DS_FIELD_R(u8, arg0, 0x47C) + 1));
}
