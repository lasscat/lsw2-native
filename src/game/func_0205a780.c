/* Converted from lsw2-cpp (func_0205a780) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Exact C function-pointer type from the frozen source (call signature unchanged). */
typedef s32 (*fn_t)(s32 *, s32, s32);

s32 func_0205a780(ds_ptr p, s32 a1, s32 a2) {
    s32 n;
    ds_ptr q;
    ds_ptr fn_va;
    s32 ret;

    n = DS_FIELD_R(s32, p, 0x28u);
    q = (ds_ptr) ((u32) p + (u32) (n >> 1));   /* ARM: add r0,r5,r0,asr #1 */
    if (n & 1) {
        ds_ptr ip = (ds_ptr) DS_FIELD_R(s32, q, 0u);   /* ldr r3,[r0] */
        ds_ptr idx = (ds_ptr) DS_FIELD_R(s32, p, 0x24u); /* ldr r1,[r5,#0x24] */
        fn_va = DS_FIELD_R(ds_ptr, (ds_ptr) ((u32) ip + (u32) idx), 0u); /* ldr r3,[r3,r1] */
    } else {
        fn_va = DS_FIELD_R(ds_ptr, p, 0x24u);  /* ldreq r3,[r5,#0x24] */
    }
    /* Single blx r3: r0=q (DS address translated at the call), r1=a1, r2=a2. */
    ret = DS_ICALL(fn_va, fn_t, DS_PTR(s32, q), a1, a2);
    /* ldr r2,[r5,#0]; lsl #30 / lsr #29 -> (a1&3)<<1; asr; and #0xff; and #3. */
    return (u8) (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, p, 0u), ret) >> ((a1 & 3) << 1)) & 3;
}
