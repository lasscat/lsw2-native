/* Converted from lsw2-cpp (func_020538c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020538c0(ds_ptr arg0, s32 arg1) {
    s32 idx;
    s32 bit;
    u16 *p;

    idx = DS_FIELD_R(s32, arg0, 0);
    if (arg1 != 0) {
        p   = DS_PTR(u16, DS_ADDR(data_02101b82) + ((u32)idx << 5));
        bit = DS_FIELD_R(s32, arg0, 4);
        *p  = (u16) (*p | (1 << bit));
        idx = DS_FIELD_R(s32, arg0, 0);
        DS_FIELD_W(u8, DS_ADDR(data_02101b94) + ((u32)idx << 5), 0, (u8) (DS_FIELD_R(u8, DS_ADDR(data_02101b94) + ((u32)idx << 5), 0) | 4));
        return;
    }
    p                                                      = DS_PTR(u16, DS_ADDR(data_02101b82) + ((u32)idx << 5));
    bit                                                    = DS_FIELD_R(s32, arg0, 4);
    *p                                                     = (u16) (*p | ~(1 << bit));
    idx                                                    = DS_FIELD_R(s32, arg0, 0);
    DS_FIELD_W(u8, DS_ADDR(data_02101b94) + ((u32)idx << 5), 0, (u8) (DS_FIELD_R(u8, DS_ADDR(data_02101b94) + ((u32)idx << 5), 0) | 4));
}
