/* Converted from lsw2-cpp (func_020ad3bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ad3bc(void) {
    const s32 value = DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x80);
    if (value != 0) {
        func_0205e860(value);
    }
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x80, 0);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0x84, 0);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0x86, 0);
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x88, 0x400141);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0x8C, 0);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0x8E, 1);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0x90, 3);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0x92, 0);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0x94, 0);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0x96, 0);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0x98, 0xC8);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0xB2, 0);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0xB4, 0x200);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0xB6, 0x7C);
}
