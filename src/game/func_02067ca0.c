/* Converted from lsw2-cpp (func_02067ca0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02067ca0(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    s32 temp_ip;

    temp_ip = DS_FIELD_R(s32, arg0, 4);
    switch (temp_ip) {                              /* irregular */
        case 0:
            func_020540cc((ds_ptr)((u32)DS_ADDR(data_02101b78) + ((u32)DS_FIELD_R(s32, arg0, 0) << 5)), (u16) (arg3 | (arg1 << 8)),
                          (u16) (arg4 | (arg2 << 8)));
            return;
        case 1:
            func_020540e4((ds_ptr)((u32)DS_ADDR(data_02101b78) + ((u32)DS_FIELD_R(s32, arg0, 0) << 5)), (u16) (arg3 | (arg1 << 8)),
                          (u16) (arg4 | (arg2 << 8)));
            return;
    }
}
