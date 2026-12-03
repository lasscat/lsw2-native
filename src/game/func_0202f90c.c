/* Converted from lsw2-cpp (func_0202f90c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202f90c(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0x0, DS_ADDR(data_020fdd84));
    if (DS_FIELD_R(ds_ptr, arg0, 0x24) != 0) {
        func_020184a0(DS_ADDR(data_02101ae4), DS_FIELD_R(ds_ptr, arg0, 0x24));
        DS_FIELD_W(ds_ptr, arg0, 0x24, 0);
    }
    if (DS_FIELD_R(ds_ptr, arg0, 0x28) != 0) {
        func_020184a0(DS_ADDR(data_02101ae4), DS_FIELD_R(ds_ptr, arg0, 0x28));
        DS_FIELD_W(ds_ptr, arg0, 0x28, 0);
    }
    if (DS_FIELD_R(ds_ptr, arg0, 0x2c) != 0) {
        func_020b973c(DS_FIELD_R(ds_ptr, arg0, 0x2c));
        DS_FIELD_W(ds_ptr, arg0, 0x2c, 0);
    }
    return arg0;
}
