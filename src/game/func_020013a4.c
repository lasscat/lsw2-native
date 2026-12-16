/* Converted from lsw2-cpp (func_020013a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_frame_tick(void) {
    u32 saved = DS_GLOBAL(u32, data_027e02a4);
    game_frame_step(DS_ADDR(data_02102900));
    if (DS_PTR(u32, DS_ADDR(data_02102988))[DS_GLOBAL(u32, data_027e02a4)] % 20 == 0) {
        game_save_request_rtc_datetime(DS_ADDR(data_02104d90));
    }
    if ((DS_GLOBAL(u32, data_027e02a8) & 0x200) == 0) {
        do {
            func_020ce878();
        } while (DS_GLOBAL(u32, data_02102838) - DS_GLOBAL(u32, data_02102840) < 2);
    }
    DS_GLOBAL(u32, data_02102840) = DS_GLOBAL(u32, data_02102838);
    func_020b07e8(DS_ADDR(data_0210794c));
    DS_GLOBAL(u32, data_027e02a4) = saved;
}
