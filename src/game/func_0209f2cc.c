/* Converted from lsw2-cpp (func_0209f2cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209f2cc(ds_ptr arg0) {
    s32 temp_r4;

    temp_r4 = DS_FIELD_R(s32, arg0, 0);
    if (temp_r4 != 0) {
        func_020c61d4(func_0205e5e8(), temp_r4);
        func_0205ab6c(DS_FIELD_R(u16, arg0, 4));
        DS_FIELD_W(s32, arg0, 0, 0);
    }
    DS_FIELD_W(u16, arg0, 6, (u16) (DS_FIELD_R(u16, arg0, 6) & ~1));
}
