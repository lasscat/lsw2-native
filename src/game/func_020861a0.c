/* Converted from lsw2-cpp (func_020861a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_is_slot_empty(s32 arg0, s32 arg1) {
    if (DS_PTR(u8, DS_ADDR(data_021043ac))[arg1] == 0) {
        return 1;
    }
    return 0;
}
