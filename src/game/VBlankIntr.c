/* Converted from lsw2-cpp (VBlankIntr) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void VBlankIntr(void) {
    DS_FIELD_W(s32, DS_ADDR(SDK_AUTOLOAD_DTCM_START), 0x3FF8, (s32) (DS_FIELD_R(s32, DS_ADDR(SDK_AUTOLOAD_DTCM_START), 0x3FF8) | 1));
}
