/* Converted from lsw2-cpp (func_0205aff8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205aff8(ds_ptr arg0) {
    DS_FIELD_W(s32, arg0, 0, 0);
    DS_FIELD_W(s32, arg0, 4, 0);
    DS_FIELD_W(ds_ptr, arg0, 8, (void *) (arg0 + 4));
    DS_GLOBAL(ds_ptr, data_021027f4)               = arg0;
}
