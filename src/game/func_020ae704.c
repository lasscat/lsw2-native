/* Converted from lsw2-cpp (func_020ae704) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ae704(ds_ptr arg0) {
    u16 err;
    u16 temp_r0;
    ds_ptr cb;

    err = DS_FIELD_R(u16, arg0, 2);
    if (err != 0u) {
        func_020ad8b4((s32) err);
        func_020ad7a4(9);
        return;
    }
    if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x20) != 2) {
        return;
    }
    temp_r0 = DS_FIELD_R(u16, arg0, 8);
    switch (temp_r0) {                              /* irregular */
        case 3:
            return;
        case 5:
            func_020ad528(DS_ADDR(data_021001b8), DS_FIELD_R(u8, arg0, 0xA), DS_FIELD_R(u8, arg0, 0xB), DS_FIELD_R(u8, arg0, 0xC),
                          (s32) DS_FIELD_R(u8, arg0, 0xD), (s32) DS_FIELD_R(u8, arg0, 0xE),
                          (s32) DS_FIELD_R(u8, arg0, 0xF));
            if (((u32) DS_FIELD_R(u16, arg0, 0x36) < 8U) ||
                (DS_FIELD_R(s32, arg0, 0x3C) != DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x88))) {
                func_020ad528(DS_ADDR(data_021001f0));
                goto block_19;
            }
            if (!(DS_FIELD_R(u8, arg0, 0x43) & 1)) {
                func_020ad528(DS_ADDR(data_02100208));
                goto block_19;
            }
            func_020ad528(DS_ADDR(data_0210021c));
            DC_InvalidateRange(DS_ADDR(data_0210b460), 0xC0);
            cb = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210b320), 0x34);
            if (cb != 0u) {
                DS_ICALL(cb, void (*)(ds_ptr), DS_ADDR(data_0210b460));
            }
            if (DS_FIELD_R(u16, DS_ADDR(data_0210b320), 4) != 0) {
                if (func_020ae868() != 0) {
                    return;
                }
                func_020ad7a4(9);
                return;
            }
            goto block_19;
        default:
        case 4:
        block_19:
            if (func_020ae63c() != 0) {
                return;
            }
            func_020ad7a4(9);
            return;
    }
}
