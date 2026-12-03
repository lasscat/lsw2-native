/* Converted from lsw2-cpp (func_0206e2a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206e2a0(ds_ptr arg0) {
    DS_FIELD_W(s32, arg0, 0x20, 0x8C);
    DS_FIELD_W(s8, arg0, 0x28, 3);
    DS_FIELD_W(s8, arg0, 0x25, 0);
    func_0206574c(DS_FIELD_R(s32, arg0, 0xC), 9, -1);
    func_0206e6cc(arg0, DS_FIELD_R(s8, arg0, 0x25));
}
