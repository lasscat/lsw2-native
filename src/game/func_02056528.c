/* Converted from lsw2-cpp (func_02056528) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02056528(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    DS_GLOBAL(s32, data_02101b70) = FX_Div(*arg1 << 0xC, 0x64000);
}
