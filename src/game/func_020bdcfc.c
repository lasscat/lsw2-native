/* Converted from lsw2-cpp (func_020bdcfc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020bdcfc(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr temp_r0;

    temp_r0 = (ds_ptr) func_020bd700((s32) arg0, (s32) arg1);
    DS_FIELD_W(s32, arg0, 0x68u, DS_FIELD_R(s32, temp_r0, 0x0u));
    DS_FIELD_W(s32, arg0, 0x6Cu, DS_FIELD_R(s32, temp_r0, 0x4u));
    return temp_r0 + 8u;
}
