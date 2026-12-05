/* Converted from lsw2-cpp (func_02033ad8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02033ad8(ds_ptr p, ds_ptr arg) {
    ds_ptr slot;

    DS_FIELD_W(ds_ptr, p, 0x0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(ds_ptr, p, 0x4, arg);
    DS_FIELD_W(u8, p, 0xc, 0);
    DS_FIELD_W(u8, p, 0xd, 0);
    DS_FIELD_W(ds_ptr, p, 0x0, DS_ADDR(data_020fdec8));
    DS_FIELD_W(ds_ptr, p, 0x10, 0);
    DS_FIELD_W(ds_ptr, p, 0x14, 0);
    DS_FIELD_W(ds_ptr, p, 0x18, 0);
    DS_FIELD_W(s8, p, 0x1c, -1);
    DS_FIELD_W(u8, p, 0x1d, 0);
    slot = DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad0);
    DS_FIELD_W(ds_ptr, slot, 8, DS_FIELD_R(ds_ptr, p, 4));
    return p;
}
