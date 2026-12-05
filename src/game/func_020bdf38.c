/* Converted from lsw2-cpp (func_020bdf38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Copy four word fields from the func_020bd700 result into self+0x68..0x74,
 * then fill the 3x8 byte array at self+0x48 with three func_020bd940 calls,
 * invoke self's slot-0x00 virtual, and return the advancing source pointer.
 */
ds_ptr func_020bdf38(ds_ptr self, ds_ptr arg1) {
    /* bl func_020bd700 ; ldr r1,[r0,#0] ; add r5,r0,#0x10 */
    ds_ptr p = (ds_ptr)func_020bd700((s32)self, (s32)arg1);
    DS_FIELD_W(u32, self, 0x68u, DS_FIELD_R(u32, p, 0x0u));
    /* add r7,r4,#0x48 ; str r1,[r4,#0x6c] ; str r1,[r4,#0x70] ; str r0,[r4,#0x74] */
    DS_FIELD_W(u32, self, 0x6cu, DS_FIELD_R(u32, p, 0x4u));
    DS_FIELD_W(u32, self, 0x70u, DS_FIELD_R(u32, p, 0x8u));
    DS_FIELD_W(u32, self, 0x74u, DS_FIELD_R(u32, p, 0xcu));

    ds_ptr src = p + 0x10u;
    ds_ptr dst = self + 0x48u;
    u32 i;
    /* r6 counter, r7 destination, r5 source; order preserved. */
    for (i = 0; i < 3u; i++) {
        src = func_020bd940(dst, src);
        dst += 0x8u;
    }

    /* mov r0,r4 ; ldr r1,[r0,#0] ; ldr r1,[r1,#0] ; blx r1 */
    DS_VCALL(self, 0x0u, void (*)(ds_ptr), self);

    /* mov r0,r5 ; pop */
    return src;
}
