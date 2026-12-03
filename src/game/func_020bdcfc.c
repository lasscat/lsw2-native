/* Converted from lsw2-cpp (func_020bdcfc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020bdcfc(ds_ptr arg0) {
    void *temp_r0;

    temp_r0                      = func_020bd700();
    DS_FIELD_W(s32, arg0, 0x68, (s32) DS_FIELD_R(s32, temp_r0, 0));
    DS_FIELD_W(s32, arg0, 0x6C, (s32) DS_FIELD_R(s32, temp_r0, 4));
    return temp_r0 + 8;
}
