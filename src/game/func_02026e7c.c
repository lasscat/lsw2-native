/* Converted from lsw2-cpp (func_02026e7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Decl-only C++ vtable class Entity26 lowered to DS_VCALL; vtable in ROM. */

void func_02026e7c(ds_ptr self, ds_ptr arg1) {
    /* ldr r1,[r1,#0x0]; ldrh r0,[r1,#0xc] */
    ds_ptr p = DS_FIELD_R(ds_ptr, arg1, 0x0);
    u16 id = DS_FIELD_R(u16, p, 0xc);
    if (id != 1 && id != 0x10) { /* cmp r0,#1; cmpne r0,#0x10; popne */
        return;
    }
    if (self == 0) { /* cmp r4,#0; popeq */
        return;
    }
    func_020140f8(self); /* mov r0,r4; bl func_020140f8 */

    /* mov r0,r4; ldr r1,[r0,#0]; ldr r1,[r1,#8]; blx r1; mov r5,r0 */
    s32 res = DS_VCALL(self, 0x08u, s32 (*)(ds_ptr), self);

    /* ldr r2,[r4,#8]; orr r2,r2,#2; str r2,[r4,#8] */
    DS_FIELD_R(u32, self, 0x8) |= 0x2u;

    /* add r1,r4,#0x200; ldrh r0,[r1,#0x12] */
    id = DS_FIELD_R(u16, self, 0x212);

    /* add r2,r4,#0x8c; mov r1,#0; cmp r0,#0x5d; bl func_02015138 */
    ds_ptr target;
    if (id == 0x5d) {
        target = func_02015138(0x5cu, 0u, (ds_ptr)((u32)self + 0x8cu));
    } else {
        target = func_02015138(id, 0u, (ds_ptr)((u32)self + 0x8cu));
    }

    /* mvn r1,#0; cmp r5,r1; strne r5,[r0,#0x1b4] */
    if (res != -1) {
        DS_FIELD_W(s32, target, 0x1b4, res);
    }
}
