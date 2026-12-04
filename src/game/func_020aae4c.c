/* Converted from lsw2-cpp (func_020aae4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020aae4c(ds_ptr out_va, ds_ptr a1, u8 a2) {
    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        ds_ptr mgr_va = DS_GLOBAL(ds_ptr, data_021092f4);
        ds_ptr res_va = DS_VCALL(mgr_va, 0x0u, ds_ptr (*)(ds_ptr, s32), mgr_va, (s32) a2);
        DS_FIELD_W(u16, out_va, 0u, DS_FIELD_R(u16, res_va, 0x6Au));
    } else if (a2 == 0u) {
        DS_FIELD_W(u16, out_va, 0u, DS_FIELD_R(u16, a1, 0x42u));
    } else {
        DS_FIELD_W(u16, out_va, 0u, 0u);
    }
}
