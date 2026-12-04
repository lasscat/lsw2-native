/* Converted from lsw2-cpp (func_0208b374) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208b374(ds_ptr arg0, u32 arg1) {
    u32 var_r4;

    if (DS_FIELD_R(s32, arg0, 0x78) & 0x14) {
        return;
    }
    var_r4 = arg1;
    if ((arg1 < 0x15U) && (func_02086e4c(DS_ADDR(data_02104d90), arg1) == 0)) {
        var_r4 = 0x19;
    }
    func_0208c2b8(arg0 + 0x40, arg0 + 8, arg0 + 0x10, 0x12A, var_r4);
    if (var_r4 >= 0x15U) {
        return;
    }
    func_0208b458(arg0, arg1);
}
