/* Converted from lsw2-cpp (func_02067154) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02067154(ds_ptr arg0, s32 arg1, ds_ptr arg2, s8 arg3) {
    DS_FIELD_W(s32, arg0, 0, arg1);
    DS_FIELD_W(s16, arg0, 0x18, (s16) DS_FIELD_R(u8, arg2, 2));
    DS_FIELD_W(s16, arg0, 0x1A, (s16) DS_FIELD_R(u8, arg2, 3));
    DS_FIELD_W(s16, arg0, 0x1E, (s16) DS_FIELD_R(u8, arg2, 6));
    DS_FIELD_W(s16, arg0, 0x1C, (s16) DS_FIELD_R(u8, arg2, 4));
    DS_FIELD_W(s16, arg0, 0x20, (s16) DS_FIELD_R(u8, arg2, 5));
    DS_FIELD_W(s8, arg0, 0x22, arg3);
    func_020671dc(arg0, arg1, arg2);
    func_020672a4(arg0, arg1, arg2);
    func_02067378(arg0, arg1, arg2);
    func_02067440(arg0, arg1, arg2);
    func_02067508(arg0, arg1, arg2);
}
