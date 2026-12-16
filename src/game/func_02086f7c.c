/* Converted from lsw2-cpp (func_02086f7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_request_rtc_datetime(s32 arg0) {
    game_rtc_read_datetime_async(arg0 + 0x44AC, DS_ADDR(func_02086f98));
}
