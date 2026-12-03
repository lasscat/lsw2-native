/* Converted from lsw2-cpp (func_02072198) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02072198(s32 arg0) {
    func_020b01a8(arg0);
    while ((func_020b01bc() != 0) && (func_020b01bc() != 5) && (func_020b01bc() != 1)) {
    }
    DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 4, s32(*)(), data_0210b348);
    if (DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x50, s32(*)(), data_0210b348) == 0) {
        do {
            DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 8, s32(*)(), data_0210b348);
        } while (DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x50, s32(*)(), data_0210b348) == 0);
    }
    func_0205ecc4(DS_ADDR(data_02102900), 0x20, 1, 0, 1, 0);
}
