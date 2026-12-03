/* Converted from lsw2-cpp (func_0205d614) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205d614(ds_ptr arg0, ds_ptr arg1) {
    if (arg1 == 0) {
        return;
    }
    if (DS_FIELD_R(ds_ptr, arg1, 8) != 0) {
        DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, arg1, 8), 4, DS_FIELD_R(ds_ptr, arg1, 4));
    }
    if (DS_FIELD_R(ds_ptr, arg1, 4) != 0) {
        DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, arg1, 4), 8, DS_FIELD_R(ds_ptr, arg1, 8));
    }
    if (arg1 == DS_FIELD_R(ds_ptr, arg0, 4)) {
        DS_FIELD_W(ds_ptr, arg0, 4, DS_FIELD_R(ds_ptr, arg1, 4));
    }
    if (arg1 == DS_FIELD_R(ds_ptr, arg0, 8)) {
        DS_FIELD_W(ds_ptr, arg0, 8, DS_FIELD_R(ds_ptr, arg1, 8));
    }
    func_0205e068(DS_FIELD_R(ds_ptr, arg0, 0x10), arg1);
}
