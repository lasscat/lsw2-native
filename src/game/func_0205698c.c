/* Converted from lsw2-cpp (func_0205698c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0205698c(s32 arg0, ds_ptr arg1) {
    ds_ptr obj = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0x0),
                               DS_FIELD_R(u8, arg1, 0x1));
    if (obj == 0) {
        return;
    }
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj,
             DS_FIELD_R(u8, arg1, 0x2), 1, 1, 0);
}
