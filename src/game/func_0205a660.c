/* Converted from lsw2-cpp (func_0205a660) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* ARM has no direct bl: the callee address is loaded from DS memory and
 * dispatched with blx r3 (arm.txt line 21, byte offset 0x34 = 52). */
typedef s32 (*fn_t)(s32 *, s32, s32);

void func_0205a660(ds_ptr p, s32 a1, s32 a2, s32 a3) {
    s32 n;
    ds_ptr q;
    s32 *qh;
    ds_ptr fn_va;
    s32 ret;
    s32 shift;
    ds_ptr byte_base;
    ds_ptr byte_va;

    n = DS_FIELD_R(s32, p, 0x28);
    q = (ds_ptr) ((u32) p + (u32) (n >> 1)); /* ARM add r0, r6, r0, asr #1 */
    qh = DS_PTR(s32, q);
    if (n & 1) {
        /* ldr r3,[q,#0]; ldr r1,[p,#0x24]; ldr r3,[r3,r1] */
        ds_ptr table = DS_FIELD_R(ds_ptr, q, 0);
        ds_ptr slot   = DS_FIELD_R(ds_ptr, p, 0x24);
        fn_va = DS_FIELD_R(ds_ptr, (u32) table + (u32) slot, 0);
    } else {
        /* ldreq r3,[p,#0x24]; beq 0x30: r3 is the function VA itself. */
        fn_va = DS_FIELD_R(ds_ptr, p, 0x24);
    }
    ret   = DS_ICALL(fn_va, fn_t, qh, a1, a2);
    shift = (a1 & 1) * 4;
    byte_base = DS_FIELD_R(ds_ptr, p, 0);
    byte_va = (ds_ptr) ((u32) byte_base + (u32) ret);
    DS_FIELD_W(u8, byte_va, 0, (u8) (DS_FIELD_R(u8, byte_va, 0) & ~(0xf << shift)));
    DS_FIELD_W(u8, byte_va, 0, (u8) (DS_FIELD_R(u8, byte_va, 0) | ((a3 & 0xf) << shift)));
}
