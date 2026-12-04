/* Converted from lsw2-cpp (func_020ad320) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ad320(void) {
    s32 var_r0;

    var_r0 = func_0205e80c(4, 3, 4);
    if (var_r0 != 0) {
        var_r0 = func_020ad354(var_r0);
    }
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x28, var_r0);
    func_02072e24();
}
