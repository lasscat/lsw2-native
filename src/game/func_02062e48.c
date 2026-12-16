/* Converted from lsw2-cpp (func_02062e48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_rtc_read_datetime_masked(s32 arg0, s32 arg1) {
    if ((arg1 & 3) == 3) {
        game_rtc_read_datetime(arg0);
        return;
    }
    if (arg1 & 1) {
        game_rtc_read_time(arg0);
        return;
    }
    if (!(arg1 & 2)) {
        return;
    }
    func_02062e2c(arg0);
}
