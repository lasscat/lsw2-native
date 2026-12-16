/* Converted from lsw2-cpp (func_0205ec4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_state_set_pending_transition(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    DS_FIELD_W(s32, (arg0 + (DS_GLOBAL(s32, data_027e02a4) << 5)), 0x48, arg1);
    DS_FIELD_W(s32, (arg0 + (DS_GLOBAL(s32, data_027e02a4) << 5)), 0x4C, arg2);
    DS_FIELD_W(s32, (arg0 + (DS_GLOBAL(s32, data_027e02a4) << 5)), 0x50, arg3);
    DS_FIELD_W(s32, (arg0 + (DS_GLOBAL(s32, data_027e02a4) << 5)), 0x54, arg4);
    DS_FIELD_W(s32, (arg0 + (DS_GLOBAL(s32, data_027e02a4) << 5)), 0x58, 0);
    DS_FIELD_W(s32, (arg0 + (DS_GLOBAL(s32, data_027e02a4) << 5)), 0x5C, 0);
    DS_FIELD_W(s32, (arg0 + (DS_GLOBAL(s32, data_027e02a4) << 5)), 0x60, 0);
    DS_FIELD_W(s32, (arg0 + (DS_GLOBAL(s32, data_027e02a4) << 5)), 0x64, 0);
}
