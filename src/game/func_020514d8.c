/* Converted from lsw2-cpp (func_020514d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020514d8 (68 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_020514d8(ds_ptr arg0) {
    s32 a;
    s32 b;
    s32 c;
    ds_ptr mark;
    ds_ptr sp0;

    a   = DS_FIELD_R(s16, arg0, 0) << 0xC;
    b   = DS_FIELD_R(s16, arg0, 2) << 0xC;
    c   = DS_FIELD_R(s16, arg0, 4) << 0xC;
    mark = ds_stack_mark();
    sp0 = ds_stack_alloc(12);
    DS_FIELD_W(u32, sp0, 0, (u32)a);
    DS_FIELD_W(u32, sp0, 4, (u32)b);
    DS_FIELD_W(u32, sp0, 8, (u32)c);
    func_020b9584(DS_FIELD_R(u8, arg0, 8), sp0);
    ds_stack_restore(mark);
    return 0;
}
