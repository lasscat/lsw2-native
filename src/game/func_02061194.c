/* Converted from lsw2-cpp (func_02061194) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02061194 (280 bytes).
 * r0=self, r1=index, r2=out_va.  An 8-byte entry is heap allocated, its id
 * word is derived by walking the list at [self+0x3c], then a table returned by
 * func_0205ab30 drives a loop of 44-byte allocations passed to func_02061f40.
 *
 * HOLD REPAIR:
 * - control_flow_unchanged: the list walk is again `if (node != 0) do {...}
 *   while (node != 0);` as in the frozen baseline and the ARM beq/bne branches.
 * - vcall_slots_evidenced: the first indirect call loads its vtable pointer
 *   from a non-zero offset of self (`ldr r2,[r0,#0x38]!`), so per the plumbing
 *   contract it is expressed as DS_FIELD_R(self,0x38) -> DS_FIELD_R(vt,0x08)
 *   -> DS_ICALL, not DS_VCALL (which would falsely claim a vtable at [sub,#0]
 *   reached through an object argument). The second call really loads its
 *   vtable from [self,#0] and keeps DS_VCALL(self, 0x14, ...).
 */
ds_ptr func_02061194(ds_ptr self, u32 index, ds_ptr out_va) {
    ds_ptr entry = func_0205e80c(0x08u, 3u, 4);
    s32 id = 0;
    ds_ptr node;
    ds_ptr table;
    u8 count;
    u8 width;
    ds_ptr data;
    ds_ptr last = 0;
    u32 i = 0;

    DS_FIELD_W(u32, entry, 0x00u, index);
    DS_FIELD_W(u32, entry, 0x04u, 0u);

    node = DS_FIELD_R(ds_ptr, self, 0x3cu);
    if (node != 0u) {
        do {
            ds_ptr rec = DS_FIELD_R(ds_ptr, node, 0x00u);
            node = DS_FIELD_R(ds_ptr, node, 0x04u);
            {
                s32 value = DS_FIELD_R(s32, rec, 0x04u);
                if (value >= id) {
                    id = value + 1;
                }
            }
        } while (node != 0u);
    }
    DS_FIELD_W(s32, entry, 0x04u, id);

    /* ldr r2,[r0,#0x38]! -> sub object at self+0x38, vtable at [sub+0];
     * ldr r2,[r2,#0x08] -> slot 8; blx r2 with r0=sub, r1=entry. */
    {
        ds_ptr sub_va = self + 0x38u;
        ds_ptr vt = DS_FIELD_R(ds_ptr, self, 0x38u);
        ds_ptr fn = DS_FIELD_R(ds_ptr, vt, 0x08u);
        DS_ICALL(fn, void (*)(ds_ptr, ds_ptr), sub_va, entry);
    }

    table = func_0205ab30((u16)index);
    count = DS_FIELD_R(u8, table, 0x00u);
    width = DS_FIELD_R(u8, table, 0x04u);
    data = table + 0x08u;

    while (i < (u32)count) {
        u32 offset = (u32)width * (i * 0x2cu);
        ds_ptr item = func_0205e80c(0x2cu, 3u, 4);
        if (item != 0u) {
            item = func_02061f40(item, data + offset, (u16)width,
                                 (u16)index, DS_FIELD_R(u32, entry, 0x04u));
        }
        if (last == 0u) {
            last = item;
        }
        i++;
    }

    DS_FIELD_W(u32, out_va, 0x00u, DS_FIELD_R(u32, entry, 0x04u));
    /* ldr r2,[r0] (vtable at self+0), ldr r2,[r2,#0x14], blx r2. */
    return DS_VCALL(self, 0x14u, ds_ptr (*)(ds_ptr, ds_ptr), self, last);
}
