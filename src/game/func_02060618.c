/* Converted from lsw2-cpp (func_02060618) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02060618(ds_ptr arg0) {
    u16 temp_r1;

    DS_FIELD_W(s8, arg0, 0xC34, 1);
    DS_GLOBAL(s32, data_027e0390)                = DS_FIELD_R(s32, arg0, 0xC2C);
    DS_GLOBAL(s32, data_027e038c)                = DS_FIELD_R(s32, arg0, 0xC30);
    GX_HBlankIntr(1);
    OS_SetIrqFunction(2, DS_ADDR(func_01ffa494));
    OS_EnableIrqMask(2);
    temp_r1             = DS_MMIO_R16(DS_REG_IME);
    DS_MMIO_W16(DS_REG_IME, 1);
    (void) OS_EnableInterrupts();
    (void) temp_r1;
    DS_MMIO_W16(DS_REG_DISPSTAT, DS_MMIO_R16(DS_REG_DISPSTAT) | (0x10));
}
