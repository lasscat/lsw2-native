/* Converted from lsw2-cpp (func_02056030) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02056030(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    s32 var_r1;

    if (*arg1 != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    func_020b3afc(DS_ADDR(data_027e0bd0), var_r1);
}
