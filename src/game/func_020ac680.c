/* Converted from lsw2-cpp (func_020ac680) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ac680(ds_ptr self) {
    DS_UNUSED(self);
    OS_DisableIrqMask(1);
    NNS_GfdInitVramTransferManager(DS_ADDR(data_0210a10c), 0x20);
    OS_EnableIrqMask(1);
}
