/* Converted from lsw2-cpp (func_02067be4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02067be4(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, u8 arg5, u8 arg6) {
    DS_FIELD_W(s32, arg0, 0, arg1);
    DS_FIELD_W(s32, arg0, 4, arg2);
    func_02053f44((u32)DS_ADDR(data_02101b78) + ((u32)arg1 << 5), 0x2000 << arg2);
    func_02067ca0(arg0, arg3, arg4, arg5, (s32) arg6);
}
