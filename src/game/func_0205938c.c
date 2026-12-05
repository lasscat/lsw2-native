/* Converted from lsw2-cpp (func_0205938c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Row of the table reached through [obj+4] -> [holder+0x2c]: 8-byte stride,
// only the byte at +5 (iteration count) is observed. Item fields: +0 vtable,
// +0xc halfword; the virtual at slot 0x44 stays in the ROM vtable.

void func_0205938c(ds_ptr obj_va, ds_ptr p_va) {
    u8 v = DS_FIELD_R(u8, p_va, 0x0);
    ds_ptr holder = DS_FIELD_R(ds_ptr, obj_va, 0x4);
    u8 count;
    if (v != 0) {
        ds_ptr rows = DS_FIELD_R(ds_ptr, holder, 0x2c);
        count = DS_FIELD_R(u8, rows + (u32) (v - 1) * 0x8u, 0x5);
    } else {
        count = 0;
    }
    if (count >= 1) {
        u32 index = (u32) (v - 1);
        u32 i = 1;
        do {
            ds_ptr item = (ds_ptr) func_02067080((s32) obj_va, index, i);
            if (item != 0 && DS_FIELD_R(u16, item, 0xc) == 4) {
                DS_VCALL(item, 0x44u, void (*)(ds_ptr), item);
            }
            i++;
        } while (i <= count);
    }
}
