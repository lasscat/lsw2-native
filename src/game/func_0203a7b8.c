/* Converted from lsw2-cpp (func_0203a7b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots. */
/* Lowered decl-only C++ vtable class Entity3A7B8 to DS_VCALL */

#define ACTOR DS_FIELD_R(ds_ptr, self, 0x4u)
#define OTHER DS_FIELD_R(ds_ptr, self, 0x10u)

void func_0203a7b8(ds_ptr self) {
    switch (DS_FIELD_R(u8, self, 0xdu)) {
        case 0:
            if (OTHER != 0u && DS_FIELD_R(u8, self, 0x14u) != 0u) {
                DS_VCALL(ACTOR, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), ACTOR, 0x54, 0, 1, 0);
            } else if (OTHER != 0u && DS_FIELD_R(u8, self, 0x14u) == 0u) {
                DS_VCALL(ACTOR, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), ACTOR, 0x53, 0, 1, 0);
                DS_VCALL(OTHER, 0x38u, void (*)(ds_ptr, ds_ptr), OTHER, ACTOR);
            } else {
                DS_FIELD_W(u8, ACTOR, 0x1adu, 0u);
                DS_FIELD_W(u8, ACTOR, 0x6bau, 0u);
                DS_FIELD_R(u8, self, 0xcu) |= 1u;
            }
            if (OTHER != 0u) {
                u16 t = DS_FIELD_R(u16, OTHER, 0x212u);
                if (t == 0x165u) {
                    func_02018200(ACTOR, OTHER, 0);
                } else {
                    func_02007154(ACTOR, OTHER);
                }
            }
            DS_FIELD_W(u8, self, 0xdu, 1u);
            break;
        case 1: {
            /* One-bit flags stored in the halfword at 0x14e of the actor. */
            if (((DS_FIELD_R(u16, ACTOR, 0x14eu) >> 1) & 1u) == 1u) {
                if (OTHER != 0u) {
                    func_02018200(ACTOR, OTHER, 0);
                }
                if (OTHER != 0u && DS_FIELD_R(u8, self, 0x14u) != 0u) {
                    DS_VCALL(OTHER, 0x38u, void (*)(ds_ptr, ds_ptr), OTHER, ACTOR);
                }
                if (DS_FIELD_R(u8, self, 0x15u) != 0u) {
                    DS_FIELD_W(u8, self, 0xdu, 2u);
                    return;
                }
                DS_FIELD_W(u8, ACTOR, 0x1adu, 0u);
                DS_FIELD_W(u8, ACTOR, 0x6bau, 0u);
                DS_FIELD_R(u8, self, 0xcu) |= 1u;
            } else {
                u16 t;
                if (OTHER == 0u) {
                    return;
                }
                t = DS_FIELD_R(u16, OTHER, 0x212u);
                if (t == 0x165u) {
                    func_02006b74(ACTOR, DS_FIELD_R(ds_vec3, OTHER, 0xb0u));
                    func_02018200(ACTOR, OTHER, 0);
                    return;
                } else {
                    ds_ptr p_va = DS_FIELD_R(ds_ptr, OTHER, 0x34u);
                    int has = (p_va != 0u);
                    if (has != 0) {
                        func_02006b74(ACTOR, DS_FIELD_R(ds_vec3, p_va, 4u));
                    } else {
                        func_02006b74(ACTOR, DS_FIELD_R(ds_vec3, OTHER, 0xb0u));
                    }
                    func_02018200(ACTOR, OTHER, 0);
                    return;
                }
            }
            break;
        }
        case 2:
            if (DS_FIELD_R(u8, OTHER, 0x216u) != 0u) {
                return;
            }
            DS_FIELD_W(u8, ACTOR, 0x1adu, 0u);
            DS_FIELD_W(u8, ACTOR, 0x6bau, 0u);
            DS_FIELD_R(u8, self, 0xcu) |= 1u;
            break;
        case 3:
            if (DS_FIELD_R(u8, ACTOR, 0x1adu) == 0u) {
                DS_FIELD_R(u8, self, 0xcu) |= 1u;
            }
            break;
        default:
            break;
    }
}

#undef ACTOR
#undef OTHER
