/* Converted from lsw2-cpp (func_0205fe58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205fe58(s32 arg0, u32 arg1, ds_ptr arg2, s32 arg3) {
    ds_ptr temp_r3;

    switch (arg1) {
        case 4:
        case 6:
            if (arg3 == 1) {
                game_state_request_transition(arg0, DS_FIELD_R(s32, arg2, 0), DS_GLOBAL(s32, data_027e02a4), 0, 0, 0);
                return;
            }
            if (arg3 == 3) {
                game_state_request_transition(arg0, DS_FIELD_R(s32, arg2, 0), DS_GLOBAL(s32, data_027e02a4), DS_FIELD_R(s32, arg2, 4),
                              DS_FIELD_R(s32, arg2, 8), 0);
                return;
            }
            game_state_request_transition(arg0, DS_FIELD_R(s32, arg2, 0), DS_GLOBAL(s32, data_027e02a4), DS_FIELD_R(s32, arg2, 4), DS_FIELD_R(s32, arg2, 8),
                          DS_FIELD_R(s32, arg2, 0xC));
            return;
        case 13:
            if (arg3 != 1) {
                return;
            }
            game_state_request_transition(arg0, 4, DS_GLOBAL(s32, data_027e02a4), 0, DS_FIELD_R(s32, arg2, 0), 0);
            return;
        case 9:
            func_02060184(arg0, DS_GLOBAL(s32, data_027e02a4), (ds_ptr)DS_FIELD_R(s32, arg2, 0), arg3 - 1, (s32)(arg2 + 4));
            return;
        case 2:
            temp_r3 = (ds_ptr)(arg0 + (DS_GLOBAL(s32, data_027e02a4) << 5));
            game_state_request_transition(arg0, DS_FIELD_R(s32, temp_r3, 8), DS_GLOBAL(s32, data_027e02a4), DS_FIELD_R(s32, temp_r3, 0xC),
                          DS_FIELD_R(s32, temp_r3, 0x10), DS_FIELD_R(s32, temp_r3, 0x14));
            return;
        default:
            return;
    }
}
