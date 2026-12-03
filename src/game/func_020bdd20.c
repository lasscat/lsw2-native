/* Converted from lsw2-cpp (func_020bdd20) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bdd20(ds_ptr arg0) {
    volatile s32 v1, v2;
    s32 d, e;

    d  = DS_FIELD_R(s32, arg0, 0x6C) - DS_FIELD_R(s32, arg0, 0x68);
    v1 = d;
    func_020bd884((s32 *) (arg0 + 0x50), d, 1);
    e  = 0x10000;
    v2 = e;
    func_020bd884((s32 *) (arg0 + 0x48), e, 0);
    func_020bd884((s32 *) (arg0 + 0x58), DS_FIELD_R(s32, arg0, 0x70), 1);
}
