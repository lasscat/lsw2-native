/* Converted from lsw2-cpp (func_020942c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020942c0 (156 bytes).
 *
 * The prologue "push {r0, r1, r2, r3}" is MWCC's argument home area.  It is
 * created because the second argument is a 4 byte aggregate passed by value:
 * MWCC keeps such a parameter in its home slot ([sp+0x2c]) instead of a
 * register and reloads it from there ("ldr r4, [sp, #0x2c]").
 *
 * The function walks the object list of the global manager (DS_GLOBAL(ds_ptr, data_027e0308),
 * whose list head is the word at +4) and, for every object whose type field
 * (+0xc) is 2 and which is not the object passed as the fifth argument,
 * measures the distance to the reference object and reports the ones that are
 * closer than the limit held in the second argument.
 */
s32 func_020942c0(ds_ptr arg0, s32 arg1, ds_ptr arg2, ds_ptr arg3, ds_ptr arg4) {
    ds_ptr node;
    ds_ptr mark;
    ds_ptr pd;
    s32 dist;

    node = DS_FIELD_R(ds_ptr, DS_ADDR(data_027e0308), 0x4u);
    if (node != 0u) {
        mark = ds_stack_mark();
        pd = ds_stack_alloc((u32)sizeof(s32));
        do {
            ds_ptr item = DS_FIELD_R(ds_ptr, node, 0x0u);
            ds_ptr v;
            node = DS_FIELD_R(ds_ptr, node, 0x4u);
            if (DS_FIELD_R(u16, item, 0xcu) != 2) {
                continue;
            }
            if (item == arg4) {
                continue;
            }
            v = DS_FIELD_R(ds_ptr, item, 0x604u);
            if (v == 0u) {
                continue;
            }
            func_0202d884(pd, arg0 + 0xb0u, item + 0xb0u);
            dist = DS_FIELD_R(s32, pd, 0u);
            if (dist < arg1) {
                func_0202d620(v, item, arg2, arg0);
            }
        } while (node != 0u);
        ds_stack_restore(mark);
    }
    return 0;
}
