/* Converted from lsw2-cpp (func_0206f748) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The manager behind DS_GLOBAL(data_0210b348) is used only through the
 * indirect call at vtable byte offset 0x3c. The frozen vcall_slots list is
 * empty, so the ARM `ldr r1,[r1,#0x3c] / blx r1` is expressed as explicit
 * vptr/slot reads plus DS_ICALL rather than an unevidenced DS_VCALL. */
void func_0206f748(ds_ptr obj) {
    ds_ptr mgr = DS_GLOBAL(ds_ptr, data_0210b348);
    ds_ptr vt;
    ds_ptr ctx;
    ds_ptr text;
    s32 first;
    s32 second;
    s32 third;

    vt = DS_FIELD_R(ds_ptr, mgr, 0);
    DS_ICALL(DS_FIELD_R(ds_ptr, vt, 0x3cu), void (*)(ds_ptr), mgr);

    ctx = obj + 0x5cu;
    func_0206574c(ctx, 6, -2);   /* r1=6, r2=6-8=-2 */
    func_02065600(ctx, 4);

    /* ARM: func_02066708 runs first, its result is spilled to [sp], then
     * func_02065be8 is called. Keep them as separate ordered statements. */
    text = game_text_decode_string(102);   /* 0x66 */
    first = func_02065be8(ctx, 1, 127, 12, text, 1);
    func_0206574c(ctx, 0, -2);   /* r1=0, r2=0-2=-2 */
    DS_FIELD_W(u32, obj, 0xa0u, (u32) first);

    text = game_text_decode_string(105);   /* 0x69 */
    second = func_02065be8(ctx, first, 86, 152, text, 1);
    text = game_text_decode_string(138);   /* 0x8a */
    third = func_02065be8(ctx, second, 170, 152, text, 1);
    DS_FIELD_W(u32, obj, 0x98u, (u32) third);

    func_02065600(ctx, 3);
    func_0206574c(ctx, 9, -2);   /* r1=9, r2=9-11=-2 */
    func_02072900(652);          /* r0=0x28c */
}
