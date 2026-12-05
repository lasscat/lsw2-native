/* Converted from lsw2-cpp (func_0203abc0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots.
   Declarations only: the original vtable remains in the ROM data. */
/* Lowered decl-only C++ vtable class Entity3ABC0 to DS_VCALL */

void func_0203abc0(ds_ptr self) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr t10_va = ds_stack_alloc(sizeof(s32));
    ds_ptr t4_va = ds_stack_alloc(sizeof(s32));
    ds_ptr t8_va = ds_stack_alloc(sizeof(s32));
    ds_ptr t4b_va = ds_stack_alloc(sizeof(s32));
    ds_ptr entity = DS_FIELD_R(ds_ptr, self, 0x4);
    ds_ptr node = DS_FIELD_R(ds_ptr, self, 0x10);
    /* Secondary base of Node3ABC0 lives 4 bytes inside the node; inline the
     * conditional node-4 lowering instead of a helper. */
    ds_ptr nb = node != 0u ? node - 4u : 0u;
    s32 result;

    if ((DS_FIELD_R(u32, entity, 0x8) & 0x802u) != 0u) {
        DS_FIELD_W(u8, self, 0xc, DS_FIELD_R(u8, self, 0xc) | 1u);
    }
    func_0203aee0(self);
    switch (DS_FIELD_R(u8, self, 0xd)) {
        case 0:
            if ((DS_FIELD_R(u32, entity, 0x194) & 0x400000u) != 0u && node != 0u) {
                DS_FIELD_W(u8, entity, 0x1ad, 1);
                DS_FIELD_W(u8, entity, 0x6ba, 1);
                DS_VCALL(entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), entity, 0x17, 1, 1, 0);
                func_02018200(entity, nb, 0);
                DS_FIELD_W(s32, self, 0x18, 30);
                DS_FIELD_W(u8, self, 0xd, 1);
                DS_FIELD_W(s32, self, 0x1c, DS_FIELD_R(s32, entity, 0xb4));
                func_02007f24(t10_va, 0.4);
                DS_FIELD_W(s32, entity, 0x64, DS_FIELD_R(s32, t10_va, 0));
                DS_FIELD_W(u8, entity, 0x40, 0);
            } else {
                DS_FIELD_W(u8, self, 0xc, DS_FIELD_R(u8, self, 0xc) | 1u);
            }
            break;
        case 1:
            if (DS_FIELD_R(s32, self, 0x18)-- == 0) {
                DS_FIELD_W(s32, entity, 0x64, 0);
                DS_FIELD_W(u8, self, 0xd, 2);
                DS_VCALL(entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), entity, 0x4a, 0, 1, 0);
                DS_FIELD_W(s32, entity, 0x194, 0);
                result = DS_VCALL(nb, 0x44u, s32 (*)(ds_ptr), nb);
                DS_VCALL(entity, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), entity, nb, result, 3);
            } else {
                func_02007f24(t4_va, 10.0);
                if (DS_FIELD_R(s32, entity, 0xb4) - DS_FIELD_R(s32, self, 0x1c) >= DS_FIELD_R(s32, t4_va, 0)) {
                    func_02007f24(t8_va, 0.115);
                    DS_FIELD_W(s32, entity, 0x64, DS_FIELD_R(s32, t8_va, 0));
                } else {
                    func_02007f24(t4b_va, 0.4);
                    DS_FIELD_W(s32, entity, 0x64, DS_FIELD_R(s32, t4b_va, 0));
                }
            }
            break;
        case 2: {
            u16 bits = DS_FIELD_R(u16, entity, 0x14e);
            if ((u32) (((u32) bits << 30) >> 31) != 1u) {
                break;
            }
            DS_VCALL(entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), entity, 0, 0, 1, 0);
            DS_FIELD_W(u8, self, 0xd, 4);
            break;
        }
        case 4: {
            u32 idx = (u32) DS_FIELD_R(u8, entity, 0x6bb) * 24u;
            DS_FIELD_W(u8, entity, 0x40, 1);
            DS_FIELD_W(u32, entity, 0x194, DS_FIELD_R(u32, DS_ADDR(data_020ef590), idx));
            DS_FIELD_W(u8, entity, 0x6ba, 0);
            DS_FIELD_W(u8, entity, 0x1ad, 0);
            DS_FIELD_W(u8, self, 0xc, DS_FIELD_R(u8, self, 0xc) | 1u);
            break;
        }
    }
    ds_stack_restore(mark);
}
