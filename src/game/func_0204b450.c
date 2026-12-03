/* Converted from lsw2-cpp (func_0204b450) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0204b450(ds_ptr arg0) {
    void *temp_r3;

    temp_r3 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (DS_FIELD_R(ds_ptr, temp_r3, 0x6AC) == NULL) {
        DS_FIELD_W(s8, arg0, 0xD, 4);
        DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 1));
        if (DS_FIELD_R(u8, temp_r3, 0x5DA) != DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A)) {
            return;
        }
        func_020a99bc(func_020aaeb4(), 9);
        return;
    }
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, temp_r3, 0x6AC), 0x1AD, 1);
}
