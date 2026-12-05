/* Converted from lsw2-cpp (func_0202faac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable stays in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0202faac(ds_ptr self)
{
    /* mov r4,r0 (self); ldr r0,[self,#4] -> entity (word) */
    ds_ptr entity = DS_FIELD_R(ds_ptr, self, 0x4u);
    /* ldr r1,=&data_020ff9b4; add r2,entity,#0x60; cmp r2,r1; beq skip */
    ds_ptr dst = entity + 0x60u;
    ds_ptr src = DS_ADDR(data_020ff9b4);
    if (dst != src) {
        /* three word loads/stores at +0, +4, +8 */
        DS_FIELD_W(u32, dst, 0x0u, DS_FIELD_R(u32, src, 0x0u));
        DS_FIELD_W(u32, dst, 0x4u, DS_FIELD_R(u32, src, 0x4u));
        DS_FIELD_W(u32, dst, 0x8u, DS_FIELD_R(u32, src, 0x8u));
    }
    /* ldr r0,[entity,#8]; bic r0,#0x200; str r0,[entity,#8] */
    DS_FIELD_W(u32, entity, 0x8u, DS_FIELD_R(u32, entity, 0x8u) & ~0x200u);
    /* ldr r0,[entity,#8]; orr r0,#0x2000; str r0,[entity,#8] */
    DS_FIELD_W(u32, entity, 0x8u, DS_FIELD_R(u32, entity, 0x8u) | 0x2000u);
    /* strb r2(#0),[entity,#0x40] */
    DS_FIELD_W(u8, entity, 0x40u, 0u);

    /* ldrb r1,[entity,#0x6bb]; cmp r1,#0x56; bne skip */
    if (DS_FIELD_R(u8, entity, 0x6BBu) == 0x56u) {
        /* str r2(#0),[sp,#0] (5th arg on stack); ldr ip,[entity,#0] (vtable);
           ldr ip,[ip,#0x24] slot 0x24; r1=7, r2=1, r3=1; blx ip */
        DS_VCALL(entity, 0x24u, u32 (*)(ds_ptr, u32, u32, u32, u32),
                 entity, 7u, 1u, 1u, 0u);
    }

    /* ldr r1,[self,#4] reload entity; ldrb r3,[entity,#0x6bb] -> v */
    u32 v = DS_FIELD_R(u8, entity, 0x6BBu);
    /* cmp r3,#0x54 / addlo/poplo (unsigned <) -> return */
    if (v < 0x54u) {
        return;
    }
    /* cmp r3,#0x63 / addhi/pophi (unsigned >) -> return */
    if (v > 0x63u) {
        return;
    }
    /* mov r0,#0xc; mul r2,v,#0xc; ldr r0,=&data_020fec72; ldrh r0,[r0,r2] */
    u16 kind = DS_FIELD_R(u16, DS_ADDR(data_020fec72), v * 0xCu);
    /* cmp r0,#0xc9 / addeq/popeq -> return */
    if (kind == 0xC9u) {
        return;
    }
    /* bl func_020b95bc(kind, entity); str r0,[self,#0x2c] (word) */
    DS_FIELD_W(u32, self, 0x2Cu, (u32)func_020b95bc(kind, entity));
}
