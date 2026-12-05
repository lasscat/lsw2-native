/* Converted from lsw2-cpp (func_0205b174) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Node layout: left(ds_ptr +0), right(ds_ptr +4), pad(u32 +8), key(u16 +0xc).
// All object pointers are 32-bit DS addresses; witness/out/flags are DS addresses too.

s32 func_0205b174(ds_ptr parent_va, ds_ptr key_va, ds_ptr out_va, ds_ptr flag1_va, ds_ptr flag2_va) {
    ds_ptr cur;
    s32 ret;

    DS_FIELD_W(ds_ptr, out_va, 0, 0);
    cur = DS_FIELD_R(ds_ptr, parent_va, 4);
    ret = (s32)(parent_va + 4);
    DS_FIELD_W(u8, flag1_va, 0, 1);
    DS_FIELD_W(u8, flag2_va, 0, 1);
    if (cur != 0) {
        do {
            ret = (s32)cur;
            if (DS_FIELD_R(u16, key_va, 0) < DS_FIELD_R(u16, cur, 0xc)) {
                cur = DS_FIELD_R(ds_ptr, cur, 0);
                DS_FIELD_W(u8, flag1_va, 0, 1);
            } else {
                DS_FIELD_W(ds_ptr, out_va, 0, cur);
                cur = DS_FIELD_R(ds_ptr, cur, 4);
                DS_FIELD_W(u8, flag1_va, 0, 0);
                DS_FIELD_W(u8, flag2_va, 0, 0);
            }
        } while (cur != 0);
    }
    return ret;
}
