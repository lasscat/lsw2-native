/* Converted from lsw2-cpp (func_0208a31c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    SLOT_KIND_SKIP = 100,
    SLOT_ID_SKIP   = 0xfa,
    SLOT_ID_COUNT  = 5,
    STATUS_FLAG_40 = 0x40,
    SEL_NONE       = -1,
};

static inline void actor_set_id(s32 idx, u16 t) {
    ds_ptr a = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)idx * 4u);
    if (DS_FIELD_R(u16, a, 0xca) != t) {
        DS_FIELD_W(u16, a, 0xca, t);
        DS_FIELD_W(u8, a, 0xd0, 1u);
    }
}

static inline void actor_set_id2(s32 idx, u16 t) {
    ds_ptr a = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)idx * 4u);
    DS_FIELD_W(u16, a + 0x600u, 0xb4u, t);
}

void func_0208a31c(ds_ptr base_va, s32 idx, s32 sel) {
    ds_ptr base;
    ds_ptr w0;
    ds_ptr actor;
    ds_ptr node;
    ds_ptr obj;
    ds_ptr pa;
    ds_ptr pb;
    s32 kind;
    u16 id;
    u8 i;

    base  = base_va;
    w0    = base + (u32)idx * 0x40u;              /* lsl #6 */
    actor = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)idx * 4u);

    if (DS_FIELD_R(u8, w0 + 0x2000u, 0x1ffu) == 0) {
        return;
    }
    if (func_02093fa8(game_world_get_level_id(DS_ADDR(data_0210930c))) != 0 && idx != 0) {
        if ((DS_GLOBAL(s32, data_027e02a8) & STATUS_FLAG_40) == 0) {
            return;
        }
    }

    kind = DS_FIELD_R(s16, w0 + 0x2100u, 0xe4u);
    if (actor != 0u && kind != SLOT_KIND_SKIP) {
        id = DS_FIELD_R(u16, actor, 0xca);
        game_party_swap_slot_character(DS_ADDR(data_0210930c), idx, kind);
        actor_set_id(idx, id);
        actor_set_id2(idx, id);
        actor = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)idx * 4u);
        DS_FIELD_W(u16, actor + 0x600u, 0xb6u,
                   DS_FIELD_R(u8, w0 + 0x2000u, 0x1feu));
    } else if (kind != SLOT_KIND_SKIP) {
        game_party_spawn_slot_actor(DS_ADDR(data_0210930c), idx, kind,
                      DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4cu) + 0xb0u, 0);
    }

    actor = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)idx * 4u);
    if (actor == 0u) {
        return;
    }
    for (i = 0; i < SLOT_ID_COUNT; i++) {
        u16 value = DS_FIELD_R(u16, w0 + 0x2100u, 0xe6u + (u32)i * 2u);
        if (value != SLOT_ID_SKIP) {
            func_020063d4(actor, value, 0u);
        }
    }
    func_02004800(actor);

    if (DS_FIELD_R(u8, game_camera_get(), 0x4au) == 0) {
        return;
    }
    if (DS_FIELD_R(u8, game_camera_get(), 0x25cu) != 0) {
        return;
    }
    if (sel == SEL_NONE) {
        return;
    }

    pa = w0 + (u32)sel * 2u + 0x21f0u;
    pb = w0 + (u32)sel * 2u + 0x21f1u;
    if (DS_FIELD_R(u8, pa, 0) == 0 && DS_FIELD_R(u8, pb, 0) == 0xffu) {
        return;
    }
    node = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4u);
    if (node == 0u) {
        return;
    }

    do {
        u8 k;
        obj = DS_FIELD_R(ds_ptr, node, 0x0u);
        k = DS_FIELD_R(u8, obj, 0x1cu);
        if ((s32)k >= 1 && (s32)k <= 4 &&
            DS_FIELD_R(u8, obj, 0x20u) == DS_FIELD_R(u8, pa, 0) &&
            DS_FIELD_R(u8, obj, 0x21u) == DS_FIELD_R(u8, pb, 0)) {
            ds_ptr fx_base;

            DS_FIELD_W(u32, actor, 0x804u, obj);
            if (idx != (s32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2au)) {
                return;
            }
            func_0200e738(actor, obj);
            /* ARM: ldr [data_0210930c]; ldr [+0x68]; ldr [+0x38c]; ldr [+4]; add #0x28. */
            fx_base = DS_FIELD_R(ds_ptr,
                      DS_FIELD_R(ds_ptr,
                      DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u),
                      0x38cu), 4u) + 0x28u;
            func_020675d8(fx_base, DS_FIELD_R(u8, obj, 0x1eu));
            return;
        }
        node = DS_FIELD_R(ds_ptr, node, 0x4u);
    } while (node != 0u);
}
