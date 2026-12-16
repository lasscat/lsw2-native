/* Converted from lsw2-cpp (func_02062e80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_rtc_read_datetime_async(s32 arg0, s32 arg1) {
    RTC_GetDateTimeAsync(arg0, arg0 + 0x10, arg1, arg0);
}
