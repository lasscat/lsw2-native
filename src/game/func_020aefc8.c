/* Converted from lsw2-cpp (func_020aefc8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020aefc8(ds_ptr arg0) {
    s32 temp_r0;
    u16 temp_r2;
    u16 temp_r3;

    const u16 result = DS_FIELD_R(u16, arg0, 2);
    if (result != 0) {
        func_020ad8b4(result);
        func_020ad7a4(9);
        return;
    }
    func_020ad528(DS_ADDR(data_02100498), DS_FIELD_R(u16, arg0, 8), DS_FIELD_R(u16, arg0, 0xA));
    temp_r2 = DS_FIELD_R(u16, arg0, 0xA);
    temp_r3 = DS_FIELD_R(u16, arg0, 8);
    if ((u32) DS_FIELD_R(u16, DS_ADDR(data_0210b320), 0xC) > (u32) temp_r2) {
        DS_FIELD_W(u16, DS_ADDR(data_0210b320), 0xC, temp_r2);
        DS_FIELD_W(u16, DS_ADDR(data_0210b320), 2, temp_r3);
    }
    temp_r0 = func_020aeed0((u16) (temp_r3 + 1));
    if (temp_r0 == 0x18) {
        func_020ad528(DS_ADDR(data_021000d0), DS_FIELD_R(u16, DS_ADDR(data_0210b320), 2));
        func_020ad7a4(7);
        func_020ad528(DS_ADDR(data_021004b0));
    } else if (temp_r0 != 2) {
        func_020ad8b4(temp_r0);
        func_020ad7a4(9);
    }
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x19);
}
