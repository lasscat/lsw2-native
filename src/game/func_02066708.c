/* Converted from lsw2-cpp (func_02066708) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02066708(s32 arg0) {
    if (func_0205cd20(arg0, DS_ADDR(data_02104918), 0x400) == 0) {
        return DS_ADDR(data_02104918);
    }
    return 0u;
}
