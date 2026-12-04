/* Converted from lsw2-cpp (NNS_G3dGeBufferOP_N) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    GE_BUFFER_OFS_IDX  = 0x00,
    GE_BUFFER_OFS_DATA = 0x04,
    GE_BUFFER_CAPACITY = 0xC0, /* 192 words */
};

/*
 * Issue geometry command `op` with `num` 32-bit parameter words from `args` (0x01ffc45c).
 * Preserves the exact original ARM reload sequence and buffer-index update order:
 *   1. Fast path (busy flag nonzero and idx + 1 + num <= 192):
 *      stores idx+1 first, reloads NNS_G3dGeBuffer, writes op at data[old_idx],
 *      returns early if num == 0, else reloads NNS_G3dGeBuffer and updated idx,
 *      copies num*4 bytes to &data[cur_idx], reloads NNS_G3dGeBuffer and adds num.
 *   2. Slow path: flushes if buffered count != 0, else re-reads busy flag and waits
 *      via func_01ffc438; then writes 32-bit op to GXFIFO (0x04000400) before
 *      calling MIi_CpuSend32(args, 0x04000400, num << 2).
 */
void NNS_G3dGeBufferOP_N(u32 op, ds_ptr args, u32 num) {
    if (DS_GLOBAL(s32, data_027e0e78) != 0) {
        ds_ptr buf      = DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer);
        u32    old_idx  = DS_FIELD_R(u32, buf, GE_BUFFER_OFS_IDX);
        u32    next_idx = old_idx + 1u;

        if (next_idx + num <= (u32)GE_BUFFER_CAPACITY) {
            DS_FIELD_W(u32, buf, GE_BUFFER_OFS_IDX, next_idx);

            buf = DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer);
            DS_FIELD_W(u32, buf, (u32)GE_BUFFER_OFS_DATA + (old_idx << 2), op);
            if (num == 0u) {
                return;
            }

            buf = DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer);
            u32 cur_idx = DS_FIELD_R(u32, buf, GE_BUFFER_OFS_IDX);
            func_020cf27c(args, buf + (u32)GE_BUFFER_OFS_DATA + (cur_idx << 2), num << 2);

            buf = DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer);
            DS_FIELD_W(u32, buf, GE_BUFFER_OFS_IDX, DS_FIELD_R(u32, buf, GE_BUFFER_OFS_IDX) + num);
            return;
        }
    }

    if (DS_FIELD_R(u32, DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer), GE_BUFFER_OFS_IDX) != 0u) {
        NNS_G3dGeFlushBuffer();
    } else if (DS_GLOBAL(s32, data_027e0e78) != 0) {
        func_01ffc438();
    }

    DS_MMIO_W32(DS_REG_GXFIFO, op);
    MIi_CpuSend32(args, DS_REG_GXFIFO, num << 2);
}
