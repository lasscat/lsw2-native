/* Converted from lsw2-cpp (func_02065078) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

extern s32 (*NNS_GfdDefaultFuncAllocTexVram)(s32, s32, s32);
extern s32 (*NNS_GfdDefaultFuncFreeTexVram)(s32);
extern s32 (*NNS_GfdDefaultFuncAllocPlttVram)(s32, u8, s32);

s32 func_02065078(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;

    if (arg1 != 0) {
        temp_r0                   = NNS_GfdDefaultFuncAllocTexVram(arg1, 0, 0);
        DS_FIELD_W(s32, arg0, 0, temp_r0);
        if (temp_r0 == 0) {
            return 0;
        }
    }
    if (arg2 != 0) {
        temp_r0_2                 = NNS_GfdDefaultFuncAllocTexVram(arg2, 1, 0);
        DS_FIELD_W(s32, arg0, 4, temp_r0_2);
        if (temp_r0_2 == 0) {
            if (arg1 != 0) {
                NNS_GfdDefaultFuncFreeTexVram(DS_FIELD_R(s32, arg0, 0));
            }
            return 0;
        }
    }
    if (arg3 != 0) {
        temp_r0_3                 = NNS_GfdDefaultFuncAllocPlttVram(arg3, arg4, 0);
        DS_FIELD_W(s32, arg0, 8, temp_r0_3);
        if (temp_r0_3 == 0) {
            if (arg1 != 0) {
                NNS_GfdDefaultFuncFreeTexVram(DS_FIELD_R(s32, arg0, 0));
            }
            if (arg2 != 0) {
                NNS_GfdDefaultFuncFreeTexVram(DS_FIELD_R(s32, arg0, 4));
            }
            return 0;
        }
    }
    DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 1));
    return 1;
}
