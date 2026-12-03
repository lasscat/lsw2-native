/* Converted from lsw2-cpp (NNS_G3dGeBufferOP_N) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 idx;        /* number of words queued in data[] */
    u32 data[192];} GeBuffer;

/* Set to 1 by NNS_G3dGeSendDL before an async GX DMA send; its address is
 * handed to MI_SendGXCommandAsyncFast, so it changes outside this code. */

enum {
    REG_G3X_GXFIFO_ADDR = 0x4000400,
    GE_BUFFER_CAPACITY  = 0xC0,
};

/*
 * Issue geometry command `op` with `num` parameter words from `args`.
 * While the DS_GLOBAL(s32, data_027e0e78) flag is set and the command plus its parameters
 * fit, they are appended to DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer) (op word, then the parameters
 * copied as num * 4 bytes). Otherwise any queued words are flushed first
 * (or, with an empty buffer and the flag set, func_01ffc438 is called), and
 * the command and parameters are written straight to the GX FIFO.
 */
void NNS_G3dGeBufferOP_N(u32 op, ds_ptr args, u32 num) {
    if (DS_GLOBAL(s32, data_027e0e78) != 0 &DS_ADDR(NNS_G3dGeBuffer)->idx + 1 + num <= GE_BUFFER_CAPACITY) {
        DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer)->data[DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer)->idx++] = op;
        if (num != 0) {
            func_020cf27c(args, DS_ADDR(NNS_G3dGeBuffer)->data[DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer)->idx], num << 2);
            DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer)->idx += num;
        }
    } else {
        if (DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer)->idx != 0) {
            NNS_G3dGeFlushBuffer();
        } else if (DS_GLOBAL(s32, data_027e0e78) != 0) {
            func_01ffc438();
        }
        *(volatile u32 *)REG_G3X_GXFIFO_ADDR = op;
        MIi_CpuSend32(args, (volatile u32 *)REG_G3X_GXFIFO_ADDR, num << 2);
    }
}
