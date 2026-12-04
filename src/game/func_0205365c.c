/* Converted from lsw2-cpp (func_0205365c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205365c(ds_ptr a0_va, s32 a1) {
    ds_ptr e_va = func_020531d8(a0_va);
    s32 flag    = func_02053964(a0_va);
    u16 head    = DS_FIELD_R(u16, e_va, 0u);

    func_020530b0(a1, 0, DS_FIELD_R(s32, a0_va, 0u), (s32) (u32) head, (u8) flag);
}
