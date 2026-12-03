/* Converted from lsw2-cpp (func_02059adc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059adc(void) {
    DS_FIELD_W(s8, DS_ADDR(data_027e0874), 0x40, 0);
    G3X_SetFog(0, 0, DS_FIELD_R(u16, DS_ADDR(data_027e0874), 0x44), DS_FIELD_R(u16, DS_ADDR(data_027e0874), 0x46));
}
