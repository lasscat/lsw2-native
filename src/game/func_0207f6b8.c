/* Converted from lsw2-cpp (func_0207f6b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207f6b8(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6, u8 arg7, s32 arg8, s32 arg9) {
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s32, arg0, 8, arg2);
    DS_FIELD_W(s32, arg0, 0xC, arg3);
    DS_FIELD_W(s32, arg0, 0x14, arg4);
    DS_FIELD_W(s32, arg0, 0x10, arg5);
    DS_FIELD_W(u8, arg0, 0x22, arg6);
    DS_FIELD_W(u8, arg0, 0x23, arg7);
    DS_FIELD_W(s32, arg0, 0x18, arg8);
    DS_FIELD_W(s32, arg0, 0x1C, arg9);
    if (DS_FIELD_R(s32, arg0, 8) == -1) {
        DS_FIELD_W(s8, arg0, 0x24, 1);
    }
    func_0207f890(arg0);
}
