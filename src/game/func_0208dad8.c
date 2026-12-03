/* Converted from lsw2-cpp (func_0208dad8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0208dad8(u32 arg0) {
    switch (func_0208da74(arg0)) {
    case 0:
        return (arg0 * 0x28) + DS_ADDR(data_020f2414);
    case 1:
        return ((arg0 - 0x2D) * 0x2C) + DS_ADDR(data_020f3e68);
    case 2:
        return ((arg0 - 0x6B) * 0x24) + DS_ADDR(data_020f3490);
    case 3:
        return ((arg0 - 0xB1) * 0x2C) + DS_ADDR(data_020f2b1c);
    case 4:
        return ((arg0 - 0xE8) * 0x28) + DS_ADDR(data_020f2144);
    default:
        return 0;
    }
}
