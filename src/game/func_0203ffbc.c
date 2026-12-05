/* Converted from lsw2-cpp (func_0203ffbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0203ffbc(ds_ptr arg0) {
    ds_ptr base;
    ds_ptr mark;
    ds_ptr p;
    ds_ptr q;
    ds_ptr v;
    ds_ptr t;
    ds_ptr obj;
    u32 idx;
    u32 q_off;

    /* ARM: sub sp, sp, #0x64 - one contiguous local frame. */
    mark = ds_stack_mark();
    base = ds_stack_alloc(0x64);
    p    = base + 0x00; /* u16 p[4]  @ sp+0x00 */
    q    = base + 0x08; /* s32 q[2]  @ sp+0x08 */
    v    = base + 0x10; /* s32 v[3]  @ sp+0x10 */
    t    = base + 0x1C; /* Tpl t     @ sp+0x1C */

    DS_FIELD_W(s32, q, 0, DS_FIELD_R(s32, DS_ADDR(data_020ed2b4), 0x8));
    DS_FIELD_W(s32, q, 4, DS_FIELD_R(s32, DS_ADDR(data_020ed2b4), 0xC));
    DS_FIELD_W(s32, v, 0, 0x1000);
    DS_FIELD_W(s32, v, 4, 0x1000);
    DS_FIELD_W(s32, v, 8, 0x1000);
    DS_FIELD_W(u16, p, 0, 0);
    DS_FIELD_W(u16, p, 2, 0);
    DS_FIELD_W(u16, p, 4, 0);

    func_020accac(t, arg0, p, v);
    idx = func_02062ae4(1);
    /* ARM: ldr r0, [r1, r0, lsl #2] - explicit 4-byte (factor 4) stride. */
    q_off = idx << 2;
    obj = func_02015138((u32) DS_FIELD_R(s32, q, q_off), 0, t);
    DS_FIELD_W(s32, obj, 0x84, 0x17);
    ds_stack_restore(mark);
    return obj;
}
