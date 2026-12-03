/* Converted from lsw2-cpp (func_0205aa40) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205aa40(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0) == 0) {
        return;
    }
    NNS_GfdRegisterNewVramTransferTask(1, (u32) (DS_FIELD_R(s32, arg0, 8) << 0x10) >> 0xD, DS_FIELD_R(s32, arg0, 4),
                                       DS_FIELD_R(u16, arg0, 2) * 2);
}
