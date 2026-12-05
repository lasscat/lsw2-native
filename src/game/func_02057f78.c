/* Converted from lsw2-cpp (func_02057f78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Decl-only C++ vtable class Entity57F78 lowered to DS_VCALL slot 0x4.
 * The original vtable (data_020ff2a0) stays in ROM data. */
void func_02057f78(ds_ptr arg0, ds_ptr a_va) {
    u8 *a = DS_PTR(u8, a_va);                    /* r6 = r1; ldrb [r6,#n] */

    s32 ent = func_02067080((s32)arg0, a[0], a[1]);
    if (ent == 0) {                              /* movs r4,r0; addeq/popeq */
        return;
    }

    ds_ptr obj = func_0205e80c(0x40u, 3u, 4);    /* r0=0x40, r1=3, r2=4 */
    if (obj != 0) {                              /* movs r5,r0; beq .L_02057fdc */
        DS_FIELD_W(ds_ptr, obj, 0x0u, DS_ADDR(data_020ff2a0)); /* str r1,[r5,#0] */
        DS_FIELD_W(u32, obj, 0x10u, 0);
        DS_FIELD_W(u32, obj, 0x28u, 0);
        DS_FIELD_W(u32, obj, 0x2cu, 0);
        DS_FIELD_W(u32, obj, 0x30u, 0);
        DS_FIELD_W(u32, obj, 0x34u, 0);
        DS_FIELD_W(u32, obj, 0x38u, 0);
        DS_FIELD_W(u32, obj, 0x3cu, 0);
    }

    /* .L_02057fdc: mov r0,r5; ldr r1,[r0,#0]; ldr r1,[r1,#4]; blx r1 */
    DS_VCALL(obj, 0x4u, void (*)(ds_ptr), obj);

    /* sp+0x18: ldrb r0,[r6,#7]; cmp r0,#0; moveq/streq 0x1000;
     * beq .L_02058010 skips the FX_Div call, whose result is stored at
     * sp+0x18 on the non-zero path. Keep the explicit branch. */
    s32 size;

    if (a[7] == 0u) {
        size = 0x1000;
    } else {
        size = FX_Div((s32) a[7] << 12, 0xa000);
    }

    /* sp+0 = a[5]; sp+4 = size; sp+8 = (a[8]!=0); sp+0xc = 1; sp+0x10 = a[2]; sp+0x14 = a[3] */
    func_0207f6b8(obj, ent, a[4], a[6], a[5], size,
                  (u8)(a[8] != 0u), (u8)1, a[2], a[3]);

    /* r0 = [data_02106d90 + 0xad8]; r1 = obj */
    func_0207f56c(DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad8u), obj);
}
