/* Converted from lsw2-cpp (func_02010b7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02010b7c(ds_ptr arg0, s32 arg1) {
    s32 v;
    s32 *vp;
    s32 *q;
    s32 *p;

    p = DS_FIELD_R(ds_ptr, arg0, 0x190);
    if (p == 0) {
        return;
    }
    if (DS_FIELD_R(u8, p, 0x2e) == 0 && arg1 == 0 && DS_FIELD_R(u8, p, 0x2f) == 0) {
        return;
    }
    q  = DS_FIELD_R(ds_ptr, arg0, 0x148);
    vp = &v;
    if (q != 0) {
        v = *q;
    } else {
        v = 0;
    }
    func_0205c4d4(DS_FIELD_R(ds_ptr, arg0, 0x190), arg0, arg0 + 0x8c, *vp >> 12, arg1);
    DS_FIELD_W(u16, arg0, 0x1a8, (u16) (DS_FIELD_R(u16, arg0, 0x1a8) | 0x200));
}
