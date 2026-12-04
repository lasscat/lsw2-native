/* Converted from lsw2-cpp (func_02093eac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02093eac(ds_ptr arg0, u32 arg1, u32 alloc_tag) {
    s32 temp_r0;

    if (arg1 > 0x3FFFFFFFU) {
        func_02075b1c();
    }
    temp_r0 = func_0205e824(arg1 * 4);
    if (temp_r0 == 0) {
        func_020e0ad4(DS_ADDR(data_020fec6c));
        ds_abort();
    }
    DS_FIELD_W(s32, arg0, 0, temp_r0);
    DS_FIELD_W(u32, arg0, 8, arg1);
}
