/* Converted from lsw2-cpp (func_020b01e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"
#include <string.h>

/* Reconstructed from USA ARM9 at 0x020b01e0 (200 bytes). */
s32 func_020b01e0(s32 arg0) {
    u32 flags;
    u16 mask;
    u16 buf[7];

    flags = OS_DisableInterrupts();
    mask  = 1 << arg0;
    if ((DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xa) & mask) == 0) {
        OS_RestoreInterrupts(flags);
        return 0;
    }
    {
        ds_ptr mark   = ds_stack_mark();
        ds_ptr buf_va = ds_stack_alloc(14u);
        MI_CpuCopy8(DS_ADDR(data_0210da88), buf_va, 14);
        memcpy(buf, DS_PTR(const u8, buf_va), 14);
        ds_stack_restore(mark);
    }
    OS_RestoreInterrupts(flags);
    if (buf[2] & mask) {
        return 2;
    }
    if (buf[3] & mask) {
        return 3;
    }
    if (buf[4] & mask) {
        return 4;
    }
    if (buf[5] & mask) {
        return 5;
    }
    if (buf[6] & mask) {
        return 6;
    }
    return 1;
}
