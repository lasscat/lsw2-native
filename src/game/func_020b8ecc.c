/* Converted from lsw2-cpp (func_020b8ecc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b8ecc (56 bytes).
 * Names and types are inferred from the binary.
 */

typedef struct {
    s32 a;
    s32 b;
    s32 c;} S0;

void func_020b8ecc(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr sp0;

    /* ARM: sub sp, sp, #0xc -> 12-byte S0 local on the DS scratch stack. */
    mark = ds_stack_mark();
    sp0 = ds_stack_alloc(12);

    /* add r0, sp, #0x0 / mov r1, #0 / mov r2, #0xc / bl func_0205e624 */
    func_0205e624(sp0, 0, 0xC);

    /* mov r1, #0x7 / strb r1, [sp, #0x0] */
    DS_FIELD_W(s8, sp0, 0, 7);

    /* ldm r0, {r0, r1, r2} / stm r4, {r0, r1, r2} : copy the 3 words to arg0 */
    *DS_PTR(S0, arg0) = *DS_PTR(S0, sp0);

    /* add sp, sp, #0xc */
    ds_stack_restore(mark);
}
