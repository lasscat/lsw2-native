/* Converted from lsw2-cpp (func_0205d158) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205d158(void) {
    u16 temp_r1;

    OS_SetIrqFunction(1, DS_ADDR(func_0205d1a0));
    OS_EnableIrqMask(1);
    temp_r1             = DS_MMIO_R16(0x04000208u);
    DS_MMIO_W16(0x04000208u, 1);
    OS_EnableInterrupts();
    DS_MMIO_W16(0x04000004u, 8);
    (void) temp_r1;
}
