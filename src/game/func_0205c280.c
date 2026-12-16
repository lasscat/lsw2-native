/* Converted from lsw2-cpp (func_0205c280) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205c280(s32 arg0, s32 arg1, u32 arg2) {
    switch (arg2) {
        case 0:
        case 4:
            return game_heap_alloc(arg1 * 0x28, 3, 4);
        case 5:
            return game_heap_alloc(arg1 * 0x1C, 3, 4);
        case 3:
            return game_heap_alloc(arg1 * 0x1C, 3, 4);
        case 11:
            return game_heap_alloc(arg1 << 5, 3, 4);
        default:
            return 0;
    }
}
