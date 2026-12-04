/* Converted from lsw2-cpp (func_0205e6e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * memcpy-style helper (0x0205e6e0): copies `size` bytes from `src` to `dst`,
 * using fast word copy (func_020cf27c) when dst/src/size are all 4-byte aligned,
 * else MI_CpuCopy8. Returns `dst`.
 */
s32 func_0205e6e0(s32 arg0, s32 arg1, s32 arg2) {
    if (((arg0 & 3) == 0) && ((arg1 & 3) == 0) && ((arg2 & 3) == 0)) {
        func_020cf27c((ds_ptr)arg1, (ds_ptr)arg0, (u32)arg2);
    } else {
        MI_CpuCopy8((ds_ptr)arg1, (ds_ptr)arg0, (u32)arg2);
    }
    return arg0;
}
