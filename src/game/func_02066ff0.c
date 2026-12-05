/* Converted from lsw2-cpp (func_02066ff0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02066ff0(ds_ptr sobj_va, u32 a, u32 b) {
    u32 idx = DS_FIELD_R(u16, sobj_va, 0xc16);
    u32 i   = 0;
    if (idx > i) {
        ds_ptr tbl_va = DS_FIELD_R(ds_ptr, sobj_va, 0x00);
        do {
            ds_ptr entry = DS_FIELD_R(ds_ptr, tbl_va, i * 4u);
            u8 d = DS_FIELD_R(u8, entry, 0x0d);
            if (a == d && b == DS_FIELD_R(u8, entry, 0x0c)) {
                return (ds_ptr) ((u32) tbl_va + (u32) i * 4u);
            }
            if (d == 0) {
                idx = i;
            }
            i++;
        } while (i < DS_FIELD_R(u16, sobj_va, 0xc16));
    }
    return (ds_ptr) ((u32) DS_FIELD_R(ds_ptr, sobj_va, 0x00) + (u32) idx * 4u);
}
