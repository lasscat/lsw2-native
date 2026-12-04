/* Converted from lsw2-cpp (func_020653d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020653d4(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0xCu) & 1u) {
        ds_ptr key0 = DS_FIELD_R(ds_ptr, arg0, 0u);
        ds_ptr key1;
        ds_ptr key2;

        if (key0 != 0u) {
            (void) DS_ICALL(DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncFreeTexVram), s32 (*)(s32), (s32) key0);
        }
        key1 = DS_FIELD_R(ds_ptr, arg0, 4u);
        if (key1 != 0u) {
            (void) DS_ICALL(DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncFreeTexVram), s32 (*)(s32), (s32) key1);
        }
        key2 = DS_FIELD_R(ds_ptr, arg0, 8u);
        if (key2 != 0u) {
            (void) DS_ICALL(DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncFreePlttVram), s32 (*)(s32), (s32) key2);
        }
        DS_FIELD_W(s32, arg0, 0u, 0);
        DS_FIELD_W(s32, arg0, 4u, 0);
        DS_FIELD_W(s32, arg0, 8u, 0);
    }
    DS_FIELD_W(u8, arg0, 0xCu, 0u);
    return 1;
}
