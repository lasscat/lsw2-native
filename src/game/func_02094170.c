/* Converted from lsw2-cpp (func_02094170) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02094170(ds_ptr arg0) {
    if (game_save_has_flag(DS_ADDR(data_02104d90), DS_FIELD_R(u8, arg0, 9)) == 0) {
        return;
    }
    func_020940c4(arg0);
}
