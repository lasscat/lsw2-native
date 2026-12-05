/* Converted from lsw2-cpp (func_020bba04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Every link field (head at +0x0, node +0x0/+0x4) is a 32-bit DS address.
 * The p_va = q_va + 4 step addresses the f4 slot of the predecessor node; the
 * final write to p_va+0 therefore updates that predecessor's f4 field, matching
 * the ARM `add r3, r2, #4` / `str r2, [r3, #0x0]`.
 */

void func_020bba04(ds_ptr head_va) {
    ds_ptr cur_va;
    ds_ptr p_va;
    ds_ptr q_va;

    cur_va = DS_FIELD_R(ds_ptr, head_va, 0);
    if (cur_va == 0) {
        return;
    }
    do {
        p_va = DS_FIELD_R(ds_ptr, cur_va, 0);
        if (p_va != 0) {
            q_va = DS_FIELD_R(ds_ptr, p_va, 0);
            if (q_va != cur_va) {
                do {
                    p_va = (ds_ptr)((u32)q_va + 4u);
                    q_va = DS_FIELD_R(ds_ptr, q_va, 4);
                } while (q_va != cur_va);
            }
            DS_FIELD_W(ds_ptr, p_va, 0, DS_FIELD_R(ds_ptr, cur_va, 4));
        }
        DS_FIELD_W(ds_ptr, cur_va, 0, 0);
        DS_FIELD_W(ds_ptr, cur_va, 4, 0);
        cur_va = DS_FIELD_R(ds_ptr, head_va, 0);
    } while (cur_va != 0);
}
