/* Converted from lsw2-cpp (func_0205ffb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Obj5FFB8 to DS_VCALL (vtable slot 0x14/4). */

void game_state_flush_slot_messages(ds_ptr self)
{
    /* ldr r1, .L_02060080; ldr r0, [r1,#0x0] -> G = DS_GLOBAL at data_027e02a4 */
    u32 g0 = DS_GLOBAL(u32, data_027e02a4);
    /* add r2, r10, r0, lsl #0x2 -> slot = self + G*4 */
    ds_ptr slot = self + g0 * 4u;
    /* ldr r5, [r2,#0xd4] */
    u32 count = DS_FIELD_R(u32, slot, 0xd4u);
    if (count == 0u) {            /* cmp r5,#0 / addeq sp,#0x20 / popeq */
        return;
    }
    /* str r0(#0), [r2,#0xd4] */
    DS_FIELD_W(u32, slot, 0xd4u, 0u);

    /* Local buf[8] (0x20 bytes) passed as ds_ptr -> DS scratch stack. */
    ds_ptr mark = ds_stack_mark();
    ds_ptr buf = ds_stack_alloc(0x20u);

    /* ldr r1,[r1,#0x0]; r2 = self + 0x94; r1 = r2 + G*32; r0 = buf; r2 = count*4 */
    func_0205e6e0((s32)buf,
                  (s32)(self + 0x94u + DS_GLOBAL(u32, data_027e02a4) * 32u),
                  (s32)(count * 4u));

    u32 i = 0u;                   /* mov r8,#0x0 */
    while (i < count) {           /* cmp r8,r5 / blo .L_02060018 */
        u32 g2 = DS_GLOBAL(u32, data_027e02a4);   /* ldr r0,[r11,#0x0] */
        /* ldr r2,[r4,r8,lsl#0x2] -> packed = buf[i] */
        u32 packed = DS_FIELD_R(u32, buf, i * 4u);
        /* ldr r0,[r10,r0,lsl#0x2] -> obj = *(self + G*4) */
        ds_ptr obj = DS_FIELD_R(ds_ptr, self, g2 * 4u);
        i = i + 1u;               /* add r8,r8,#1 */
        u32 lo = (u16)packed;     /* lsl r1,r2,#0x10; lsr r7,r1,#0x10 */
        u32 lo_hi = packed >> 16; /* lsr r6,r2,#0x10 */
        /* add r9,r4,r8,lsl#0x2 -> &buf[i] (post-increment) */
        ds_ptr item = buf + i * 4u;
        /* ldr ip,[ip,#0x14] / blx ip : slot 0x14, receiver obj first */
        if (DS_VCALL(obj, 0x14u, u32 (*)(ds_ptr, u32, ds_ptr, u32),
                     obj, lo, item, lo_hi) == 0u) {
            func_0205fe58((s32)self, lo, item, (s32)lo_hi);
        }
        i = i + lo_hi;            /* add r8,r8,r6 */
    }
    ds_stack_restore(mark);
}
