/* Converted from lsw2-cpp (func_020576d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020576d8(void) {
    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        func_020b04f0(DS_ADDR(data_0210794c), 0x3E, 0, 0xFF);
    }
    func_020a3458(game_camera_get(), 1);
}
