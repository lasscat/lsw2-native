/* Converted from lsw2-cpp (func_02066b4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02066b4c(ds_ptr src_va, u32 count, ds_ptr dst_va) {
    u16 *src = (src_va != 0u) ? DS_PTR(u16, src_va) : NULL;
    u8 *dst = (dst_va != 0u) ? DS_PTR(u8, dst_va) : NULL;
    u32 i;
    for (i = 0; i < count; i++) {
        dst[i] = func_02066c18(src[i]);
    }
}
