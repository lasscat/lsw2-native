/* Converted from lsw2-cpp (func_020581fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020581fc (132 bytes).
 * Names and types are inferred from the binary.
 *
 * func_0202d934 is called with five arguments: the fifth one (-0x1000) is
 * passed on the stack at sp+0.  The binary also stores -0x1000 into sp+4,
 * a slot that is never read back, so that slot is modelled as a volatile
 * local (the same technique used by the already matched sibling
 * func_02058280).  Both writes share the single value computed in ip.
 */

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

void func_020581fc(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    s32 a;
    s32 b;
    volatile s32 sp4;

    a = func_02067080(arg0, arg1[0], arg1[1]);
    b = func_02067080(arg0, arg1[2], arg1[3]);
    if (a != 0 && b != 0) {
        ds_ptr mark = ds_stack_mark();
        ds_ptr v_va = ds_stack_alloc((u32)sizeof(Vec3));
        Vec3 *v = (Vec3 *)ds_va_to_host(v_va);
        v->x = DS_FIELD_R(s32, (ds_ptr)b, 0xb0);
        v->y = DS_FIELD_R(s32, (ds_ptr)b, 0xb4);
        v->z = DS_FIELD_R(s32, (ds_ptr)b, 0xb8);
        sp4 = -0x1000;
        func_0202d934(a, (s32)v_va, arg1[4], arg1[5], sp4);
        ds_stack_restore(mark);
    }
}
