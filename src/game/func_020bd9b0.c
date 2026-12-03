/* Converted from lsw2-cpp (func_020bd9b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bd9b0(ds_ptr arg0) {
    volatile s32 v1, v2, v3;
    s32 a;

    a  = DS_FIELD_R(s32, arg0, 0x68) << 1;
    v1 = a;
    func_020bd884((s32 *) (arg0 + 0x48), a, 1);
    a  = DS_FIELD_R(s32, arg0, 0x6C) << 1;
    v2 = a;
    func_020bd884((s32 *) (arg0 + 0x50), a, 1);
    a  = DS_FIELD_R(s32, arg0, 0x70) << 1;
    v3 = a;
    func_020bd884((s32 *) (arg0 + 0x58), a, 1);
}
