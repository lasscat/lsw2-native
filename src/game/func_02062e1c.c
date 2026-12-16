/* Converted from lsw2-cpp (func_02062e1c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_rtc_read_time(s32 arg0) {
    RTC_GetTime(arg0 + 0x10);
}
