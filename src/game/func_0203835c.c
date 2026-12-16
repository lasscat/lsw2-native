/* Converted from lsw2-cpp (func_0203835c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity3835C to DS_VCALL */
/* Default state block copied into the object; it stays in the ROM data. */
void func_0203835c(ds_ptr obj)
{
    /* mov r4,r0 ; ldr r0,[r4,#0x4] -> p = obj.field(0x4) */
    ds_ptr p = DS_FIELD_R(ds_ptr, obj, 0x4u);

    game_actor_clear_slot_flag((s32)p, 4);     /* mov r1,#0x4 ; bl func_0200c834 */
    game_actor_clear_slot_flag((s32)p, 5);     /* mov r1,#0x5 ; bl func_0200c834 */

    /* ldr r3,[r0,#0x0] -> vtable; ldr r3,[r3,#0x30] -> slot 0x30; blx r3
       args: r0=p, r1=0x20d, r2=1 */
    DS_VCALL(p, 0x30u, u32 (*)(ds_ptr, u32, u32),
             p, 0x20du, 1u);

    /* ldr r2,[r0,#0x0] -> vtable; ldr r2,[r2,#0x34] -> slot 0x34; blx r2
       args: r0=p, r1=1 */
    DS_VCALL(p, 0x34u, u32 (*)(ds_ptr, u32),
             p, 1u);

    /* mov r2,#0x0 ; str r2,[sp,#0x0] -> 5th arg on stack = 0
       ldr ip,[r0,#0x0]; ldr ip,[ip,#0x24] -> slot 0x24; blx ip
       args: r0=p, r1=0x47, r2=0, r3=1, [sp]=0 */
    DS_VCALL(p, 0x24u, u32 (*)(ds_ptr, u32, u32, u32, u32),
             p, 0x47u, 0u, 1u, 0u);

    /* add r2,p,#0x60; ldr r1,=&data_020ff9b4; cmp r2,r1; beq skip */
    ds_ptr dst = p + 0x60u;
    ds_ptr src = DS_ADDR(data_020ff9b4);
    if (dst != src) {
        /* three 32-bit word copies at +0, +4, +8 */
        DS_FIELD_W(u32, dst, 0x0u, DS_FIELD_R(u32, src, 0x0u));
        DS_FIELD_W(u32, dst, 0x4u, DS_FIELD_R(u32, src, 0x4u));
        DS_FIELD_W(u32, dst, 0x8u, DS_FIELD_R(u32, src, 0x8u));
    }

    /* ldr r1,[p,#0x8]; orr r1,r1,#0x800; str r1,[p,#0x8] */
    DS_FIELD_W(u32, p, 0x8u, DS_FIELD_R(u32, p, 0x8u) | 0x800u);
    /* mov r2,#0x1d; str r2,[p,#0x84] */
    DS_FIELD_W(u32, p, 0x84u, 0x1du);
    /* mov r0,#0x1; strb r0,[obj,#0xd] (byte store) */
    DS_FIELD_W(u8, obj, 0xdu, 1u);
}
