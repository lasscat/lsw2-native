/* Converted from lsw2-cpp (func_02062e38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_rtc_read_datetime(s32 arg0) {
    RTC_GetDateTime(arg0, arg0 + 0x10);
}
