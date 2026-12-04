/* Converted from lsw2-cpp (func_020597ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020597ac(s32 arg0, ds_ptr arg1) {
    ds_ptr base;
    s32 i;
    s32 cond;

    base = (ds_ptr) func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (base == 0) {
        return;
    }
    if (DS_FIELD_R(u16, base, 0xC) != 4) {
        return;
    }
    i    = 1;
loop:
    if ((DS_FIELD_R(u8, base, i * 2 + 0x1DE) == 0xFF) ||
        (DS_FIELD_R(u8, base, i * 2 + 0x1DF) == 0)) {
        cond = 0;
    } else {
        cond = 1;
    }
    if (cond == 0) {
        DS_FIELD_W(u8, base, i * 2 + 0x1DE, DS_FIELD_R(u8, base, 0x88));
        DS_FIELD_W(u8, base, i * 2 + 0x1DF, DS_FIELD_R(u8, base, 0x89));
    } else {
        i++;
        if (i < 0x19) {
            goto loop;
        }
    }
    DS_FIELD_W(u8, base, 0x1DC, DS_FIELD_R(u8, base, 0x1DC) + 1);
}
