/* Converted from lsw2-cpp (func_0209679c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209679c(ds_ptr self) {
    /* r6 = [self+4] = head (cur); early return when the list is empty. */
    ds_ptr cur = DS_FIELD_R(ds_ptr, self, 0x4u);
    while (cur != 0) {
        /* r8 = [cur+0] = elem; flag word at [elem+0x28], test bit 0. */
        ds_ptr e = DS_FIELD_R(ds_ptr, cur, 0x0u);
        if ((DS_FIELD_R(u32, e, 0x28u) & 1u) == 1u) {
            int first = 1; /* r7 = 1 (true) */
            if (cur != DS_FIELD_R(ds_ptr, self, 0x4u)) {
                cur   = DS_FIELD_R(ds_ptr, cur, 0x8u); /* sub */
                first = 0;
            }
            DS_VCALL(self, 0x0cu, void (*)(ds_ptr, ds_ptr), self, e);
            if (e != 0) {
                DS_VCALL(e, 0x04u, void (*)(ds_ptr), e);
            }
            if (first) {
                cur = DS_FIELD_R(ds_ptr, self, 0x4u);
            }
        }
        if (cur != 0) {
            cur = DS_FIELD_R(ds_ptr, cur, 0x4u); /* next */
        }
    }
}
