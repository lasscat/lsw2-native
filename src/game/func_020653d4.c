/* Converted from lsw2-cpp (func_020653d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

extern void (*NNS_GfdDefaultFuncFreeTexVram)(void *);
extern void (*NNS_GfdDefaultFuncFreePlttVram)(void *);

s32 func_020653d4(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0xC) & 1) {
        if (DS_FIELD_R(ds_ptr, arg0, 0) != 0) {
            NNS_GfdDefaultFuncFreeTexVram(DS_FIELD_R(ds_ptr, arg0, 0));
        }
        if (DS_FIELD_R(ds_ptr, arg0, 4) != 0) {
            NNS_GfdDefaultFuncFreeTexVram(DS_FIELD_R(ds_ptr, arg0, 4));
        }
        if (DS_FIELD_R(ds_ptr, arg0, 8) != 0) {
            NNS_GfdDefaultFuncFreePlttVram(DS_FIELD_R(ds_ptr, arg0, 8));
        }
        DS_FIELD_W(s32, arg0, 0, 0);
        DS_FIELD_W(s32, arg0, 4, 0);
        DS_FIELD_W(s32, arg0, 8, 0);
    }
    DS_FIELD_W(u8, arg0, 0xC, 0U);
    return 1;
}
