/* Converted from lsw2-cpp (func_020aa7c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020aa7c0(ds_ptr self, ds_ptr node) {
    /* r5=self; r0 = self+0x394 = sub; vtable slot 0x14 gates the function. */
    ds_ptr sub = self + 0x394u;
    if (DS_VCALL(sub, 0x14u, ds_ptr (*)(ds_ptr), sub) == 0) {
        return;
    }
    DS_FIELD_W(u32, node, 0x24u, 4u); /* str r0,[r4,#0x24] : f24 = 4 */
    ds_ptr p = DS_FIELD_R(ds_ptr, node, 0x0u); /* r1 = [node+0] = head */
    /* cmpne r0,r1 with r0 = node+4 (&data): copy only when p != 0 && &data != p */
    if (p != 0 && node + 0x4u != p) {
        DS_FIELD_W(u32, node, 0x4u, DS_FIELD_R(u32, p, 0x0u));  /* a */
        DS_FIELD_W(u32, node, 0x8u, DS_FIELD_R(u32, p, 0x4u));  /* b */
        DS_FIELD_W(u32, node, 0xcu, DS_FIELD_R(u32, p, 0x8u));  /* c */
    }
    DS_FIELD_W(ds_ptr, node, 0x0u, node + 0x4u); /* head = &node->data */
    if (DS_FIELD_R(s32, node, 0x1cu) > 0x3000) { /* cmp r0,#0x3000 / popgt */
        return;
    }
    DS_VCALL(sub, 0x0cu, void (*)(ds_ptr, ds_ptr), sub, node); /* r0=sub, r1=node */
    func_0205e84c((s32)node); /* bl func_0205e84c with r0 = node */
}
