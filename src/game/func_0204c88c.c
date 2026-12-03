/* Converted from lsw2-cpp (func_0204c88c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0204c88c(ds_ptr arg0, u16 arg1) {
    DS_FIELD_W(u16, arg0, 0, arg1);
    DS_FIELD_W(s32, arg0, 4, func_0205ab30(DS_FIELD_R(u16, arg0, 0)));
}
