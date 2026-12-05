/* Converted from lsw2-cpp (func_02044a94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Settings block referenced from the state record; bit 1 of the byte at 0x0c
// enables the transition handled here.
typedef struct {
    u8 pad00[0xc];
    u8 flags;
} StateConfig;

typedef struct {
    s32 state;
    u8 pad04[8];
    ds_ptr config;
    ds_ptr entity;
    u8 pad14[0xc];
    s32 next_state;
} StateData;

typedef struct {
    u8 pad00[0x10];
    ds_ptr data;
} StateOwner;

/* Baseline can_enter, lowered to pure C11 with ds_ptr addresses: the two
 * bit tests and the 0/3/6 state switch (and all three result statements)
 * are kept in the helper, not inlined into the caller. */
static inline bool can_enter(ds_ptr s_va) {
    ds_ptr cfg_va = DS_FIELD_R(ds_ptr, s_va, 0xc);
    if (!(DS_FIELD_R(u8, cfg_va, 0xc) & 2u) ||
        (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, s_va, 0x10), 0x6c4) & 2u)) {
        return false;
    }
    switch (DS_FIELD_R(s32, s_va, 0x0)) {
        case 0:
        case 3:
        case 6:
            return true;
    }
    return false;
}

s32 func_02044a94(ds_ptr owner_va, s32 event, s32 arg) {
    ds_ptr s_va;
    ds_ptr entity;

    if (event != 7) {
        return 1;
    }
    s_va = DS_FIELD_R(ds_ptr, owner_va, 0x10);
    if (!can_enter(s_va)) {
        return 1;
    }
    entity = DS_FIELD_R(ds_ptr, s_va, 0x10);
    func_02029198((s32) entity, arg + 0xb0);
    func_02004b00(entity);
    DS_VCALL(entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
             entity, 0x3c, 1, 1, 0);
    DS_FIELD_W(u32, s_va, 0x20, 6u);
    DS_FIELD_W(u32, s_va, 0x0, 6u);
    return 0;
}
