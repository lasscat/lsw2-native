/* Converted from lsw2-cpp (func_02037054) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* obj->+0x148 is a DS address of a fixed-point word; obj->+0x174 is a DS address
 * of a 6-byte range record {lo:u16, kind:u16, unk:u16}. The scan advances the
 * record pointer by 6 bytes and compares v (value >> 12) against each lo. */

s32 func_02037054(ds_ptr arg0) {
    ds_ptr obj_va;
    ds_ptr src_va;
    ds_ptr r_va;
    s32 v;
    s32 tmp;
    u16 kind;

    obj_va = DS_FIELD_R(ds_ptr, arg0, 4);
    src_va = DS_FIELD_R(ds_ptr, obj_va, 0x148);
    r_va   = DS_FIELD_R(ds_ptr, obj_va, 0x174);

    /* ldrne r0,[r0,#0]/strne [sp]; moveq r0,#0/streq [sp]. */
    if (src_va != 0) {
        tmp = DS_FIELD_R(s32, src_va, 0);
    } else {
        tmp = 0;
    }
    v = tmp >> 12;

    /* cmp r2,#0; beq return 0; cmp v,r->lo; blt return 0; then the scan:
     * kind check (return 1 for 6/2), ldrh [r2,#6]! advancing r, and
     * bge back to the kind check while v >= the new lo. */
    if (r_va != 0) {
        while (v >= (s32) DS_FIELD_R(u16, r_va, 0)) {
            kind = DS_FIELD_R(u16, r_va, 2);
            if (kind == 6 || kind == 2) {
                return 1;
            }
            r_va = (ds_ptr) ((u32) r_va + 6u);
        }
    }
    return 0;
}
