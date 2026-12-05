/* Converted from lsw2-cpp (func_02010a24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* self->+0x190 is a DS address of a control block whose +0x28 halfword gates
 * this call. self->+0x148 is a DS address of a word value; the value (or 0) is
 * shifted right 12 and passed by value as the 5th argument. The local is not
 * passed as a DS address, so no ds_stack allocation is required. */

void func_02010a24(ds_ptr self_va, u16 arg) {
    ds_ptr ctrl_va;
    ds_ptr p_va;
    s32 v;
    s32 *vp;
    ds_ptr sub_va;

    ctrl_va = DS_FIELD_R(ds_ptr, self_va, 0x190);
    if (arg == DS_FIELD_R(u16, ctrl_va, 0x28)) {
        return;
    }
    func_0205c8b0((s32) ctrl_va, (s32) self_va);

    vp = &v;
    p_va = DS_FIELD_R(ds_ptr, self_va, 0x148);
    if (p_va != 0) {
        v = DS_FIELD_R(s32, p_va, 0);
    } else {
        v = 0;
    }
    func_0205c37c(ctrl_va, self_va, (s32) arg, (ds_ptr)((u32) self_va + 0x8Cu),
                  *vp >> 12);

    sub_va = (ds_ptr)((u32) self_va + 0x100u);
    DS_FIELD_W(u16, sub_va, 0xA8u, (u16) (DS_FIELD_R(u16, sub_va, 0xA8u) | 0x200u));
}
