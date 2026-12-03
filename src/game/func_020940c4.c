/* Converted from lsw2-cpp (func_020940c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020940c4(ds_ptr arg0) {
    func_0206763c(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                  DS_FIELD_R(u8, arg0, 6));
    func_020675d8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                  DS_FIELD_R(u8, arg0, 7));
    if (DS_FIELD_R(u8, arg0, 8) != 0) {
        if (arg0 != NULL) {
            func_02062748(arg0);
            func_0205e84c(arg0);
        }
        return 1;
    }
    return 0;
}
