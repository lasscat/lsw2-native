/* Converted from lsw2-cpp (NNS_G3dGeFlushBuffer) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    GE_BUFFER_OFS_IDX  = 0x00,
    GE_BUFFER_OFS_DATA = 0x04,
};

/*
 * Flush queued geometry commands to the GX command FIFO (0x01ffc3d8).
 * Waits via func_01ffc438 if data_027e0e78 is nonzero, then if NNS_G3dGeBuffer
 * is installed and non-empty, sends count * 4 bytes to GXFIFO (0x04000400)
 * via MIi_CpuSend32 and resets the buffer index to 0.
 */
void NNS_G3dGeFlushBuffer(void) {
    if (DS_GLOBAL(s32, data_027e0e78) != 0) {
        func_01ffc438();
    }

    ds_ptr buf = DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer);
    if (buf != 0u) {
        u32 count = DS_FIELD_R(u32, buf, GE_BUFFER_OFS_IDX);
        if (count != 0u) {
            MIi_CpuSend32(buf + (u32)GE_BUFFER_OFS_DATA, DS_REG_GXFIFO, count << 2);
            DS_FIELD_W(u32, DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer), GE_BUFFER_OFS_IDX, 0u);
        }
    }
}
