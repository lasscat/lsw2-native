/* Converted from lsw2-cpp (func_0203a7b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity3A7B8 to DS_VCALL */

// One-bit flags stored in the halfword at 0x14e of the actor.
typedef struct ActorFlags {
    u16 bit0 : 1;
    u16 bit1 : 1;} ActorFlags;

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

#define ACTOR DS_FIELD_R(ds_ptr, self, 0x4)
#define OTHER DS_FIELD_R(ds_ptr, self, 0x10)

void func_0203a7b8(ds_ptr self) {
    switch (DS_FIELD_R(u8, self, 0xd)) {
        case 0:
            if (OTHER != 0 && DS_FIELD_R(u8, self, 0x14) != 0) {
                ACTOR->action(0x54, 0, 1, 0);
            } else if (OTHER != 0 && DS_FIELD_R(u8, self, 0x14) == 0) {
                ACTOR->action(0x53, 0, 1, 0);
                OTHER->unknown38(ACTOR);
            } else {
                DS_FIELD_W(u8, ACTOR, 0x1ad, 0);
                DS_FIELD_W(u8, ACTOR, 0x6ba, 0);
                DS_FIELD_R(u8, self, 0xc) |= 1;
            }
            if (OTHER != 0) {
                u16 t = DS_FIELD_R(u16, OTHER, 0x212);
                if (t == 0x165) {
                    func_02018200(ACTOR, OTHER, 0);
                } else {
                    func_02007154(ACTOR, OTHER, t);
                }
            }
            DS_FIELD_W(u8, self, 0xd, 1);
            break;
        case 1: {
            ActorFlags *flags = (ActorFlags *) ((s8 *) ACTOR + 0x14e);
            if (flags->bit1 == 1) {
                if (OTHER != 0) {
                    func_02018200(ACTOR, OTHER, 0);
                }
                if (OTHER != 0 && DS_FIELD_R(u8, self, 0x14) != 0) {
                    OTHER->unknown38(ACTOR);
                }
                if (DS_FIELD_R(u8, self, 0x15) != 0) {
                    DS_FIELD_W(u8, self, 0xd, 2);
                    return;
                }
                DS_FIELD_W(u8, ACTOR, 0x1ad, 0);
                DS_FIELD_W(u8, ACTOR, 0x6ba, 0);
                DS_FIELD_R(u8, self, 0xc) |= 1;
            } else {
                if (OTHER == 0) {
                    return;
                }
                u16 t = DS_FIELD_R(u16, OTHER, 0x212);
                if (t == 0x165) {
                    func_02006b74(ACTOR, DS_FIELD_R(Vec3, OTHER, 0xb0));
                    func_02018200(ACTOR, OTHER, 0);
                    return;
                } else {
                    Vec3 *p = DS_FIELD_R(ds_ptr, OTHER, 0x34);
                    int has = (p != 0);
                    if (has != 0) {
                        func_02006b74(ACTOR, *(Vec3 *) ((s8 *) p + 4));
                    } else {
                        func_02006b74(ACTOR, DS_FIELD_R(Vec3, OTHER, 0xb0));
                    }
                    func_02018200(ACTOR, OTHER, 0);
                    return;
                }
            }
            break;
        }
        case 2:
            if (DS_FIELD_R(u8, OTHER, 0x216) != 0) {
                return;
            }
            DS_FIELD_W(u8, ACTOR, 0x1ad, 0);
            DS_FIELD_W(u8, ACTOR, 0x6ba, 0);
            DS_FIELD_R(u8, self, 0xc) |= 1;
            break;
        case 3:
            if (DS_FIELD_R(u8, ACTOR, 0x1ad) == 0) {
                DS_FIELD_R(u8, self, 0xc) |= 1;
            }
            break;
        default:
            break;
    }
}
