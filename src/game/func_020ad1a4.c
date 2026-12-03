/* Converted from lsw2-cpp (func_020ad1a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020ad1a4(ds_ptr arg0) {
    DS_FIELD_W(s32, arg0, 0x60, 0);
    MIi_CpuClearFast(0, arg0, 0x70);
    return arg0;
}
