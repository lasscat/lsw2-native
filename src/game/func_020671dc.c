/* Converted from lsw2-cpp (func_020671dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020671dc(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    ds_ptr base;
    ds_ptr elem;
    u32 i;

    if (DS_FIELD_R(u16, arg0, 0x18) == 0) {
        return;
    }
    base = DS_FIELD_R(ds_ptr, arg1, 0xc);
    if (base != 0u) {
        base = func_020e4600(base, DS_FIELD_R(u16, arg0, 0x18), 8, 0, DS_ADDR(func_020676cc), 0);
    }
    DS_FIELD_W(ds_ptr, arg0, 4, base);
    DS_FIELD_W(ds_ptr, arg1, 0xc,
               DS_FIELD_R(ds_ptr, arg1, 0xc) + ((u32)DS_FIELD_R(u16, arg0, 0x18) * 8u + 8u));

    elem = arg2 + 0x10u;
    for (i = 0; i < DS_FIELD_R(u16, arg0, 0x18); i++) {
        func_02067710(DS_FIELD_R(ds_ptr, arg0, 4) + i * 8u, arg1, (u8)i, elem,
                      DS_FIELD_R(u8, arg0, 0x22));
        elem = elem + DS_FIELD_R(u16, elem, 0);
    }
}
