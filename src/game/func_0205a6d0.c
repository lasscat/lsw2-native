/* Converted from lsw2-cpp (func_0205a6d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef s32 (*fn_t)(ds_ptr, s32, s32);

void func_0205a6d0(ds_ptr p, s32 a1, s32 a2, s32 a3) {
    s32 n;
    ds_ptr q;
    ds_ptr fn_va;
    s32 ret;
    s32 shift;

    /* ARM: ldr r0,[r6,#0x28]; add r0,r6,r0,asr #1 */
    n = DS_FIELD_R(s32, p, 0x28);
    q = (ds_ptr) ((u32) p + (u32) (n >> 1));
    if (n & 1) {
        /* ldr r3,[q,#0]; ldr r1,[p,#0x24]; ldr r3,[r3,r1] -> blx r3 */
        ds_ptr table = DS_FIELD_R(ds_ptr, q, 0);
        ds_ptr off_va = DS_FIELD_R(ds_ptr, p, 0x24);
        fn_va = DS_FIELD_R(ds_ptr, table, off_va);
    } else {
        /* ldreq r3,[r6,#0x24] -> blx r3 */
        fn_va = DS_FIELD_R(ds_ptr, p, 0x24);
    }
    /* The ARM has no direct bl: the call is an indirect blx through r3. */
    ret = DS_ICALL(fn_va, fn_t, q, a1, a2);

    /* ARM lsl r1,r5,#0x1e / lsr r5,r1,#0x1d -> (a1 & 3) << 1 */
    shift = (a1 & 3) << 1;
    {
        ds_ptr byte_va = (ds_ptr) ((u32) DS_FIELD_R(ds_ptr, p, 0) + (u32) ret);

        DS_FIELD_W(u8, byte_va, 0,
                   (u8) (DS_FIELD_R(u8, byte_va, 0) & ~(3 << shift)));
        DS_FIELD_W(u8, byte_va, 0,
                   (u8) (DS_FIELD_R(u8, byte_va, 0) | ((a3 & 3) << shift)));
    }
}
