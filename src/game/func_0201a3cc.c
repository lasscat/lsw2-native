/* Converted from lsw2-cpp (func_0201a3cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0201a3cc(ds_ptr arg0, s32 arg1, s32 arg2, s8 arg3, s32 arg4, s32 arg5, s32 arg6, u8 arg7) {
    func_02017908(arg0, 0x2000, arg1, arg2);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fd0c8));
    DS_FIELD_W(s8, arg0, 0xD4, 0);
    DS_FIELD_W(s32, arg0, 0xD8, arg6);
    DS_FIELD_W(s8, arg0, 0xDC, arg3);
    DS_FIELD_W(s8, arg0, 0xDD, (s8) arg4);
    DS_FIELD_W(s8, arg0, 0xDE, (s8) arg5);
    DS_FIELD_W(u8, arg0, 0xDF, arg7);
    return arg0;
}
