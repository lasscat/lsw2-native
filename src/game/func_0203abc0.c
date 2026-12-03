/* Converted from lsw2-cpp (func_0203abc0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots.
   Declarations only: the original vtable remains in the ROM data. */
/* Lowered decl-only C++ vtable class Entity3ABC0 to DS_VCALL */

/* Secondary base of Node3ABC0: lives at offset 4 inside Node3ABC0. */
class NodeBase {
public:
    s32 pad;
};

class Node3ABC0 : public Entity3ABC0, public NodeBase {
public:
    virtual void unknown30();
    virtual void unknown34();
    virtual void unknown38();
    virtual void unknown3c();
    virtual void unknown40();
    virtual s32 unknown44(); /* Slot 0x44. */
};

class EntityObject : public Entity3ABC0 {
public:
    u8 pad00[0x14a];
    unsigned short flag0 : 1;
    unsigned short flag1 : 1;
    unsigned short pad01 : 14;
};

class Manager3ABC0 {
public:
    u8 pad00[4];
    EntityObject *entity;
    u8 pad08[4];
    u8 flagC;
    u8 state;
    u8 pad0e[2];
    NodeBase *node;
    u8 pad14[4];
    s32 counter;
    s32 last;
};

void func_0203abc0(ds_ptr self) {
    s32 t10;
    s32 t4;
    s32 t8;
    s32 t4b;

    if (DS_FIELD_R(s32, self->entity, 0x8) & 0x802) {
        self->flagC |= 1;
    }
    func_0203aee0(self);
    switch (self->state) {
        case 0:
            if ((DS_FIELD_R(s32, self->entity, 0x194) & 0x400000) && (static_cast<Node3ABC0 *>(self->node) != 0)) {
                DS_FIELD_W(u8, self->entity, 0x1ad, 1);
                DS_FIELD_W(u8, self->entity, 0x6ba, 1);
                self->entity->action(0x17, 1, 1, 0);
                func_02018200(self->entity, static_cast<Node3ABC0 *>(self->node), 0);
                self->counter = 30;
                self->state   = 1;
                self->last    = DS_FIELD_R(s32, self->entity, 0xb4);
                func_02007f24(&t10, 0.4);
                DS_FIELD_W(s32, self->entity, 0x64, t10);
                DS_FIELD_W(u8, self->entity, 0x40, 0);
            } else {
                self->flagC |= 1;
            }
            break;
        case 1:
            if (self->counter-- == 0) {
                DS_FIELD_W(s32, self->entity, 0x64, 0);
                self->state                          = 2;
                self->entity->action(0x4a, 0, 1, 0);
                DS_FIELD_W(s32, self->entity, 0x194, 0);
                NodeBase *ob                          = self->node;
                self->entity->interact((Node3ABC0 *) ob, ((Node3ABC0 *) ob)->unknown44(), 3);
            } else {
                func_02007f24(&t4, 10.0);
                if (DS_FIELD_R(s32, self->entity, 0xb4) - self->last >= t4) {
                    func_02007f24(&t8, 0.115);
                    DS_FIELD_W(s32, self->entity, 0x64, t8);
                } else {
                    func_02007f24(&t4b, 0.4);
                    DS_FIELD_W(s32, self->entity, 0x64, t4b);
                }
            }
            break;
        case 2: {
            if (self->entity->flag1 == 1) {
                self->entity->action(0, 0, 1, 0);
                self->state = 4;
            }
            break;
        }
        case 4:
            DS_FIELD_W(u8, self->entity, 0x40, 1);
            DS_FIELD_W(s32, self->entity, 0x194, DS_FIELD_R(s32, DS_ADDR(data_020ef590), DS_FIELD_R(u8, self->entity, 0x6bb) * 24));
            DS_FIELD_W(u8, self->entity, 0x6ba, 0);
            DS_FIELD_W(u8, self->entity, 0x1ad, 0);
            self->flagC |= 1;
            break;
    }
}
