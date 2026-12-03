/* Converted from lsw2-cpp (func_02060694) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02060694(ds_ptr arg0) {
    DS_FIELD_W(s8, arg0, 0xC34, 0);
    GX_HBlankIntr(0);
    OS_DisableIrqMask(2);
    DS_MMIO_W16(0x04000004u, DS_MMIO_R16(0x04000004u) & (~0x10));
}
