/* Converted from lsw2-cpp (func_0205e084) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205e084(ds_ptr arg0, s32 arg1, ds_ptr arg2, s32 arg3) {
    DS_FIELD_W(s32, arg2, 4, (s32) DS_FIELD_R(s32, arg0, 0x18));
    DS_FIELD_W(s32, arg0, 0x18, arg1);
    DS_FIELD_W(u16, arg0, 0x1E, (u16) (DS_FIELD_R(u16, arg0, 0x1E) + arg3));
}
