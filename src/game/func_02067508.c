/* Converted from lsw2-cpp (func_02067508) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02067508(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    void *p;
    u8 *data;
    u32 i;

    if (DS_FIELD_R(u16, arg0, 0x20) == 0) {
        return;
    }
    p = DS_FIELD_R(ds_ptr, arg1, 0xC);
    if (p != 0) {
        p = (void *) func_020e4600(p, DS_FIELD_R(u16, arg0, 0x20), 0xC, 0, DS_ADDR(func_02067b5c), 0);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x14, p);
    DS_FIELD_W(ds_ptr, arg1, 0xC, DS_FIELD_R(u16, arg0, 0x20) * 0xC + 8 + DS_FIELD_R(ds_ptr, arg1, 0xC));
    data                           = arg2 + 0x10 + DS_FIELD_R(u16, arg2, 0xC);
    i                              = 0;
    while (i < (u32) DS_FIELD_R(u16, arg0, 0x20)) {
        func_02067b70(DS_FIELD_R(ds_ptr, arg0, 0x14) + i * 0xC, DS_FIELD_R(u8, data, 3), data,
                      (void *) (data + DS_FIELD_R(u8, data, 2)));
        data = (u8 *) data + DS_FIELD_R(u16, data, 0);
        i++;
    }
}
