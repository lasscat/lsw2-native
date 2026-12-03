/* Converted from lsw2-cpp (func_02056090) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02056090(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    func_02068260(DS_ADDR(data_027e0864), *arg1);
    func_02068134(DS_ADDR(data_027e0864));
}
