/* Converted from lsw2-cpp (func_0202c1d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0202c1d4(ds_ptr arg0, s32 arg1) {
    s32 temp_r0;

    func_0202c0cc(arg0, 0);
    temp_r0 = func_0202f784(DS_FIELD_R(s32, arg0, 0x20), arg1);
    if (temp_r0 != 0) {
        func_0202c118(arg0, temp_r0, 0, 0);
    }
    return temp_r0;
}
