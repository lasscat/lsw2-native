/* Converted from lsw2-cpp (func_020ad13c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The prologue "push {r0, r1, r2, r3}" is MWCC's argument home area, created
 * only for variadic functions.  The third argument is a 4 byte aggregate, so
 * MWCC keeps it in its home slot ([sp+0x10]) instead of a register and the
 * callee reloads it from there.
 *
 * The field at +0x158 is read through a volatile pointer, so the second read
 * inside the branch cannot be folded into the first one and the comparison
 * survives.  The volatile local "t" gives the 4 byte stack slot that holds
 * the value which is written back to +0x158 at the end. */
void func_020ad13c(ds_ptr out_va, ds_ptr p, s32 a2, ...) {
    s32 *out = (out_va != 0u) ? DS_PTR(s32, out_va) : NULL;
    volatile s32 t;
    s32 b;

    *out = DS_FIELD_R(s32, p, 0x154);
    b    = DS_FIELD_R(s32, p, 0x158);
    t    = b;
    if (DS_FIELD_R(s32, p, 0x154) == a2) {
        if (DS_FIELD_R(s32, p, 0x158) == b) {
            return;
        }
    }
    DS_FIELD_W(s32, p, 0x154, a2);
    DS_FIELD_W(s32, p, 0x158, t);
    DS_FIELD_W(s32, p, 0x160, -1);
}
