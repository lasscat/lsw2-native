/* Converted from lsw2-cpp (func_02086f98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_update_rtc_timestamp(void) {
    s32 y;
    s32 month;
    s32 idx;
    s32 days;

    y     = DS_FIELD_R(s32, DS_ADDR(data_02108d84), 0x4B8) + 2000;
    days  = DS_FIELD_R(s32, DS_ADDR(data_02108d84), 0x4C0);
    month = DS_FIELD_R(s32, DS_ADDR(data_02108d84), 0x4BC);
    y -= 2000;
    idx = month - 1;
    days += y * 365 + (y >> 2);
    days += DS_FIELD_R(s32, DS_ADDR(data_020f86f8), (u32)idx << 2);
    days += ((y & 3) != 0 || month > 2);
    DS_FIELD_W(s32, DS_ADDR(data_02108d84), 0x4D4, (days - 1) * 86400 + 0x80000000 +
        (DS_FIELD_R(s32, DS_ADDR(data_02108d84), 0x4D0) +
         (DS_FIELD_R(s32, DS_ADDR(data_02108d84), 0x4CC) * 60 + DS_FIELD_R(s32, DS_ADDR(data_02108d84), 0x4C8) * 3600)));
}
