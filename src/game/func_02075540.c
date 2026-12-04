/* Converted from lsw2-cpp (func_02075540) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02075540(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_ptr table_va;
    ds_ptr arr_va;
    ds_ptr sub_va;
    s32 i;
    s32 j;

    table_va = DS_FIELD_R(ds_ptr, arg0, 0u);
    arr_va   = DS_FIELD_R(ds_ptr, table_va, (u32) arg1 * 4u);
    for (i = 0; i < (s32) DS_FIELD_R(u8, arr_va, 0u); i++) {
        u8 rec_id;
        s32 sub_count;

        func_02074c7c(arr_va, i, arg2);
        rec_id    = DS_FIELD_R(u8, arr_va, 1u + (u32) i * 2u);
        sub_va    = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 0u), (u32) rec_id * 4u);
        sub_count = (s32) DS_FIELD_R(u8, sub_va, 0u);
        for (j = 0; j < sub_count; j++) {
            if ((s32) DS_FIELD_R(u8, sub_va, 1u + (u32) j * 2u) == arg1) {
                func_02074c7c(sub_va, j, arg2);
                break;
            }
        }
    }
}
