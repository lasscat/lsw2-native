/* Converted from lsw2-cpp (func_02084b1c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02084b1c(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0xEB9) == 0) {
        return;
    }
    MI_StopDma(2);
    DS_MMIO_W16(0x04001040, (u16) DS_FIELD_R(u16, arg0, 0xD38));
    DS_MMIO_W16(0x04001040u + 4, 0xC0);
    MI_HBlankDmaCopy16(2, arg0 + 0xD3A, 0x04001040, 2);
}
