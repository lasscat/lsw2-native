/* Converted from lsw2-cpp (func_0203c014) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0203c014(ds_ptr self, ds_ptr e) {
    ds_ptr entity;
    /* stm r5,{r2,r4}: [self+0] = data_020fdbc4, [self+4] = e */
    DS_FIELD_W(ds_ptr, self, 0x0u, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(ds_ptr, self, 0x4u, e);
    DS_FIELD_W(u8, self, 0xcu, 0u); /* strb r0,[r5,#0xc] */
    DS_FIELD_W(u8, self, 0xdu, 0u); /* strb r0,[r5,#0xd] */
    /* str r1,[r5,#0]: second, distinct write of data_020fe1b0 to vptr */
    DS_FIELD_W(ds_ptr, self, 0x0u, DS_ADDR(data_020fe1b0));

    ds_ptr node = func_0205e824(0x1cu); /* mov r0,#0x1c / bl (proto ds_ptr(u32)) */
    if (node != 0) { /* cmp r0,#0 / beq .L_0203c070 */
        DS_FIELD_W(ds_ptr, node, 0x0u, 0u);  /* vptr = 0 */
        DS_FIELD_W(u32, node, 0x4u, 0u);     /* unk04 = 0 */
        DS_FIELD_W(ds_ptr, node, 0xcu, self); /* owner = self */
        DS_FIELD_W(u32, node, 0x10u, 0u);    /* unk10 = 0 */
        DS_FIELD_W(u32, node, 0x14u, 0u);    /* unk14 = 0 */
        DS_FIELD_W(u8, node, 0x18u, 0u);     /* unk18 = 0 */
        entity = DS_FIELD_R(ds_ptr, self, 0x4u); /* ldr r1,[r5,#4] */
        DS_FIELD_W(ds_ptr, node, 0x8u, entity);  /* entity field */
    }
    DS_FIELD_W(ds_ptr, self, 0x10u, node); /* str r0,[r5,#0x10] : node link */

    entity = DS_FIELD_R(ds_ptr, self, 0x4u); /* ldr r0,[r5,#4] */
    DS_FIELD_W(ds_ptr, entity, 0x690u, self); /* str r5,[r0,#0x690] */
    /* ldr r4,[e+0] = vtable; ldr r4,[vtable+0x24] = slot 36;
       args r0=e, r1=0 (mov r1,#0), r2=1, r3=1 (mov r3,r2), [sp]=0 */
    DS_VCALL(e, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), e, 0, 1, 1, 0);
    return self; /* mov r0,r5 */
}
