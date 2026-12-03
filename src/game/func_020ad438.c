/* Converted from lsw2-cpp (func_020ad438) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ad438(void) {
    s32 temp;

    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x40, 0xc80);
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x3c, 0x220);
    if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x38) == 0) {
        func_020ad528(DS_ADDR(data_020ffe28), 0xc80);
        temp                                  = func_0205e838(DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x40) + 0x1f);
        DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x18, temp);
        DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x38, (temp + 0x1f) & ~0x1f);
    }
    if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x24) == 0) {
        func_020ad528(DS_ADDR(data_020ffe40), DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x3c));
        temp                                  = func_0205e838(DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x3c) + 0x1f);
        DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x1c, temp);
        DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x24, (temp + 0x1f) & ~0x1f);
    }
    func_020ad528(DS_ADDR(data_020ffe28), DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x40));
    func_020ad528(DS_ADDR(data_020ffe40), DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x3c));
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x2c, 0);
    DS_FIELD_W(u16, DS_ADDR(data_0210b320), 0x8, 0);
    DS_FIELD_W(u16, DS_ADDR(data_0210b320), 0xe, 1);
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x30, 0);
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x10, 0);
    if (func_020ade64() == 0) {
        return 0;
    }
    return 1;
}
