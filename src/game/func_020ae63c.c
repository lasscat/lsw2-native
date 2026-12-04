/* Converted from lsw2-cpp (func_020ae63c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ae63c(void) {
    s32 temp_r0;

    temp_r0 = WM_GetAllowedChannel();
    if (temp_r0 == 0x8000) {
        func_020ad8b4(3);
        return 0;
    }
    if (temp_r0 == 0) {
        func_020ad8b4(0x16);
        return 0;
    }
    if (DS_FIELD_R(u16, DS_ADDR(data_0210b320), 6) == 0) {
    loop_6:
        DS_FIELD_W(u16, DS_ADDR(data_0210b320), 0x64, (u16) (DS_FIELD_R(u16, DS_ADDR(data_0210b320), 0x64) + 1));
        if ((u32) DS_FIELD_R(u16, DS_ADDR(data_0210b320), 0x64) > 0x10U) {
            DS_FIELD_W(u16, DS_ADDR(data_0210b320), 0x64, 1U);
        }
        if (!(temp_r0 & (1 << (DS_FIELD_R(u16, DS_ADDR(data_0210b320), 0x64) - 1)))) {
            goto loop_6;
        }
    } else {
        DS_FIELD_W(u16, DS_ADDR(data_0210b320), 0x64, (u16) DS_FIELD_R(u16, DS_ADDR(data_0210b320), 6));
    }
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0x66, WM_GetDispersionScanPeriod());
    DS_FIELD_W(ds_ptr, DS_ADDR(data_0210b320), 0x60, DS_ADDR(data_0210b460));
    temp_r0 = WM_StartScan(DS_ADDR(func_020ae704), DS_ADDR(data_0210b380));
    if (temp_r0 == 2) {
        return 1;
    }
    func_020ad8b4(temp_r0);
    return 0;
}
