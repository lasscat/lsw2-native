/* Converted from lsw2-cpp (func_020bdad8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Build the 3x8 byte array at obj+0x48 by repeatedly calling func_020bd940,
 * then invoke the object's slot-0x00 virtual and return src+2.
 * All addresses are 32-bit DS virtual addresses; field accesses are word-wide.
 */
ds_ptr func_020bdad8(ds_ptr obj, ds_ptr arg) {
    /* bl func_020bd700 ; ldr r1,[r0,#0] ; add r4,r0,#0xc */
    ds_ptr p = (ds_ptr)func_020bd700((s32)obj, (s32)arg);
    DS_FIELD_W(u32, obj, 0x68, DS_FIELD_R(u32, p, 0x0u));
    /* str r1,[r7,#0x6c] ; add r6,r7,#0x48 ; ldr r0,[r0,#8] ; str r0,[r7,#0x70] */
    DS_FIELD_W(u32, obj, 0x6c, DS_FIELD_R(u32, p, 0x4u));
    DS_FIELD_W(u32, obj, 0x70, DS_FIELD_R(u32, p, 0x8u));

    ds_ptr src = p + 0xcu;
    ds_ptr dst = obj + 0x48u;
    u32 i;
    /* r5 counter (0..2), r6 destination, r4 source; order preserved. */
    for (i = 0; i < 3u; i++) {
        src = func_020bd940(dst, src);
        dst += 0x8u;
    }

    /* mov r0,r7 ; ldr r1,[r0,#0] ; ldr r1,[r1,#0] ; blx r1 */
    DS_VCALL(obj, 0x0u, void (*)(ds_ptr), obj);

    /* add r0,r4,#2 */
    return src + 0x2u;
}
