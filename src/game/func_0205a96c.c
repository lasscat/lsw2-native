/* Converted from lsw2-cpp (func_0205a96c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205a96c(ds_ptr arg0, s16 arg1) {
    DS_FIELD_W(s8, arg0, 0, 0);
    DS_FIELD_W(s16, arg0, 2, arg1);
    DS_FIELD_W(s32, arg0, 4, func_0205e818(arg1 * 2, 3, 4));
    return arg0;
}
