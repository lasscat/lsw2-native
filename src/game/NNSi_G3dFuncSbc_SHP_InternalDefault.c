/* Converted from lsw2-cpp (NNSi_G3dFuncSbc_SHP_InternalDefault) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void NNSi_G3dFuncSbc_SHP_InternalDefault(ds_ptr arg0, s32 arg1, ds_ptr arg2) {
    s32 var_r0;
    u8 var_r6;

    if (DS_FIELD_R(ds_ptr, arg0, 0x20) != NULL) {
        var_r6 = DS_FIELD_R(u8, arg0, 0x91);
    } else {
        var_r6 = 0;
    }
    if (var_r6 == 1) {
        DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) & ~0x40));
        DS_FIELD_R(ds_ptr, arg0, 0x20)(arg0);
        if (DS_FIELD_R(ds_ptr, arg0, 0x20) != NULL) {
            var_r6 = DS_FIELD_R(u8, arg0, 0x91);
        } else {
            var_r6 = 0;
        }
        var_r0 = DS_FIELD_R(s32, arg0, 8) & 0x40;
    } else {
        var_r0 = 0;
    }
    if ((var_r0 == 0) && !(DS_FIELD_R(s32, arg0, 8) & 0x100)) {
        NNS_G3dGeSendDL(arg2 + DS_FIELD_R(s32, arg2, 8), DS_FIELD_R(s32, arg2, 0xC));
    }
    if (var_r6 == 2) {
        DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) & ~0x40));
        DS_FIELD_R(ds_ptr, arg0, 0x20)(arg0);
        if (DS_FIELD_R(ds_ptr, arg0, 0x20) != NULL) {
            var_r6 = DS_FIELD_R(u8, arg0, 0x91);
        } else {
            var_r6 = 0;
        }
    }
    if (var_r6 != 3) {
        return;
    }
    DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) & ~0x40));
    DS_FIELD_R(ds_ptr, arg0, 0x20)(arg0);
}
