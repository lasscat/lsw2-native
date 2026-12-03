/* Converted from lsw2-cpp (func_02018210) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02018210 (104 bytes).
 *
 * A variadic function (the original keeps r0-r3 in an argument home area).
 * The two halfword aggregates are passed by value to func_02098504 together
 * with the address of a local copy of the halfword at +0xca; if the callee
 * changed that local, the new value is stored back and a flag byte is set.
 * The callee's result is returned unchanged, which keeps it in r0 across the
 * update code.
 */
typedef struct {
    u16 v;} HalfVal;

s32 func_02018210(ds_ptr self, u16 a1, u16 a2, ...) {
    u16 x;
    volatile u16 y;
    s32 r;

    x = DS_FIELD_R(u16, self, 0xca);
    r = func_02098504(&x, a1, a2);
    y = x;
    if (DS_FIELD_R(u16, self, 0xca) != x) {
        DS_FIELD_W(u16, self, 0xca, x);
        DS_FIELD_W(u8, self, 0xd0, 1);
    }
    return r;
}
