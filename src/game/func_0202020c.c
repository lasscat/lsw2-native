/* Converted from lsw2-cpp (func_0202020c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202020c(ds_ptr arg0, s32 arg1) {
    func_02011384();
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fd538));
    DS_FIELD_W(s32, arg0, 0x224, 0);
    DS_FIELD_W(s16, arg0, 0x1BE, 0x78);
    DS_FIELD_W(s8, arg0, 0x1BC, 0);
    DS_FIELD_W(s32, arg0, 0x218, 0);
    DS_FIELD_W(s32, arg0, 0x21C, 0);
    if (arg1 == 0x185) {
        func_020202bc(arg0);
    } else if (arg1 != 0x57) {
        DS_FIELD_W(s8, arg0, 0x1BC, 2);
    } else {
        DS_FIELD_W(s8, arg0, 0x1BC, 6);
        func_020202bc(arg0);
    }
    return arg0;
}
