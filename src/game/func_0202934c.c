/* Converted from lsw2-cpp (func_0202934c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202934c(ds_ptr arg0, ds_ptr arg1) {
    s32 arr[3];
    void *p;
    if (arg1 != NULL) {
        p = arg1 + 0xB0;
    } else {
        arr[0] = 0;
        arr[1] = 0;
        arr[2] = 0;
        p      = arr;
    }
    DS_FIELD_W(s32, arg0, 0, DS_FIELD_R(s32, p, 0));
    DS_FIELD_W(s32, arg0, 4, DS_FIELD_R(s32, p, 4));
    DS_FIELD_W(s32, arg0, 8, DS_FIELD_R(s32, p, 8));
}
