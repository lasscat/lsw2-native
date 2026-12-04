/* Converted from lsw2-cpp (func_02075b34) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02075b34(ds_ptr vec, u32 new_cap, u32 alloc_tag) {
    ds_ptr temp_r0;
    DS_UNUSED(alloc_tag);

    if (new_cap > 0x3FFFFFFFU) {
        func_02075b1c();
    }
    temp_r0 = func_0205e824(new_cap * 4u);
    if (temp_r0 == 0u) {
        func_020e0ad4(DS_ADDR(data_020fec6c));
        ds_abort();
    }
    DS_FIELD_W(ds_ptr, vec, 0, temp_r0);
    DS_FIELD_W(u32, vec, 8, new_cap);
}
