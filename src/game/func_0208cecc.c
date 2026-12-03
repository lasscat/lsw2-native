/* Converted from lsw2-cpp (func_0208cecc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208cecc(s32 arg0) {
    if (!(DS_GLOBAL(s32, data_027e02a8) & 0x40)) {
        func_0208ce8c(arg0);
        return;
    }
    func_020b04f0(DS_ADDR(data_0210794c), 0x2B, 0, 0xFF);
}
