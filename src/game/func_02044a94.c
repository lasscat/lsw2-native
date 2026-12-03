/* Converted from lsw2-cpp (func_02044a94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Settings block referenced from the state record; bit 1 of the byte at 0x0c
// enables the transition handled here.
typedef struct StateConfig {
    u8 pad00[0xc];
    u8 flags; // 0x0c.} StateConfig;

typedef struct StateData {
    s32 state;           // 0x00.
    u8 pad04[8];         // 0x04..0x0b.
    ds_ptr config; // 0x0c.
    ds_ptr entity;      // 0x10.
    u8 pad14[0xc];       // 0x14..0x1f.
    s32 next_state;      // 0x20.} StateData;

typedef struct StateOwner {
    u8 pad00[0x10];
    ds_ptr data; // 0x10.} StateOwner;

static inline bool can_enter(StateData *s) {
    if (!(s->config->flags & 2) || (DS_FIELD_R(u8, s->entity, 0x6c4) & 2)) {
        return false;
    }
    switch (s->state) {
        case 0:
        case 3:
        case 6:
            return true;
    }
    return false;
}

s32 func_02044a94(ds_ptr owner_va, s32 event, s32 arg) {
    StateOwner *owner = (owner_va != 0u) ? DS_PTR(StateOwner, owner_va) : NULL;
    if (event != 7) {
        return 1;
    }
    StateData *s = owner->data;
    if (!can_enter(s)) {
        return 1;
    }
    func_02029198(s->entity, arg + 0xb0);
    func_02004b00(s->entity);
    DS_VCALL(s->entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), s->entity, 0x3c, 1, 1, 0);
    s->state = s->next_state = 6;
    return 0;
}
