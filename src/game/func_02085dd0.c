/* Converted from lsw2-cpp (func_02085dd0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02085dd0(ds_ptr arg0, ds_ptr arg1) {
    func_02063118(arg1, 0xC);
    DS_FIELD_W(u8, arg0, 0x455D, (u8) DS_FIELD_R(u8, arg1, 8));
    DS_FIELD_W(u8, arg0, 0x455E, (u8) DS_FIELD_R(u8, arg1, 9));
}
