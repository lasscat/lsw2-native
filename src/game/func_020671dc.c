/* Converted from lsw2-cpp (func_020671dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020671dc(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    void *base;
    u8 *elem;
    u32 i;

    if (DS_FIELD_R(u16, arg0, 0x18) == 0) {
        return;
    }
    base = DS_FIELD_R(ds_ptr, arg1, 0xc);
    if (base != 0) {
        base = func_020e4600(base, DS_FIELD_R(u16, arg0, 0x18), 8, 0, func_020676cc, 0);
    }
    DS_FIELD_W(ds_ptr, arg0, 4, base);
    DS_FIELD_W(ds_ptr, arg1, 0xc, DS_FIELD_R(ds_ptr, arg1, 0xc) + (DS_FIELD_R(u16, arg0, 0x18) * 8 + 8));
    elem                          = arg2 + 0x10;
    for (i = 0; i < DS_FIELD_R(u16, arg0, 0x18); i++) {
        func_02067710((u8 *) DS_FIELD_R(ds_ptr, arg0, 4) + i * 8, arg1, i, elem, DS_FIELD_R(u8, arg0, 0x22));
        elem = elem + DS_FIELD_R(u16, elem, 0);
    }
}
