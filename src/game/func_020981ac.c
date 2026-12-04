/* Converted from lsw2-cpp (func_020981ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020981ac(ds_ptr arg0) {
    func_02096278(arg0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff940));
    DS_FIELD_W(s8, arg0, 0x2C, 0);
    DS_FIELD_W(s8, arg0, 0x2D, 0);
    DS_FIELD_W(s8, arg0, 0x2E, 0);
    return arg0;
}
