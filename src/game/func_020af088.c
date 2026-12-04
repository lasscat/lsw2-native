/* Converted from lsw2-cpp (func_020af088) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_020af088(ds_ptr callback, u16 channel) {
    return WM_MeasureChannel((s32)callback, 3, 0x11, channel, 0x1E);
}
