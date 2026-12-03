/* Converted from lsw2-cpp (func_02059ec0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059ec0(ds_ptr arr_va, u32 n) {
    u16 *arr = (arr_va != 0u) ? DS_PTR(u16, arr_va) : NULL;
    u32 i;
    for (i = 1; i < (n >> 1); i++) {
        arr[i] += arr[i - 1];
    }
}
