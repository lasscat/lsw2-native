/* Converted from lsw2-cpp (func_020af330) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020af330(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0x6F4) != 0) {
        func_020af3e4(arg0);
    }
    func_020af42c(arg0);
    if (func_020af594(arg0) == 0) {
        return 1;
    }
    if ((DS_FIELD_R(u8, arg0, 0x6F4) != 0) && (func_020af460(arg0) == 0)) {
        return 2;
    }
    return 0;
}
