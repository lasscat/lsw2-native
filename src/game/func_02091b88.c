/* Converted from lsw2-cpp (func_02091b88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Entry {
    u8 pad[2];
    u8 auxiliary_selector;
    u8 pad2[0x15];
} Entry;

/* ARM: ldr r6,[entity] / ldr r6,[r6,#0x24] / blx r6. The frozen vcall_slots
 * list contains only 0x08 and 0x1c, so this slot-0x24 call is expressed as an
 * explicit vptr/slot read plus DS_ICALL (same sequence, no unevidenced slot). */
static inline void dispatch_setup(ds_ptr o) {
    ds_ptr vt = DS_FIELD_R(ds_ptr, o, 0);
    DS_ICALL(DS_FIELD_R(ds_ptr, vt, 0x24u),
             void (*)(ds_ptr, s32, s32, s32, s32), o, 0, 1, 1, 0);
}

enum {
    ENTITY_BYTES                = 0x834,
    ENTITY_ALIGNMENT            = 4,
    CONSTRUCTION_UNIT_COMPONENT = 0x1000,
    PRIOR_ENTITY_FLAG           = 2,
    AUXILIARY_A_DISABLED        = 0xB,
    AUXILIARY_B_DISABLED        = 7,
    SELECTED_SLOT_MODE          = 0x40,
    SPECIAL_ENTITY_BASE         = 0x54,
    SPECIAL_ENTITY_STRIDE       = 12
};

ds_ptr game_party_spawn_slot_actor(ds_ptr holder, s32 slot_index, s32 entity_selector,
                     s32 source_position, u8 replace_existing) {
    ds_ptr mark;
    ds_ptr scratch;
    ds_ptr zeros;
    ds_ptr units;
    ds_ptr record;
    ds_ptr slot_va;
    s32 preserved_value;
    ds_ptr entity;
    s32 use_selected_slot;
    s32 auxiliary_selector;
    ds_ptr related_object;
    u8 selector;
    ds_ptr manager;
    s32 selected;
    ds_ptr context;

    preserved_value = -1;
    slot_va = holder + (u32) slot_index * 4u;

    /* Frozen ARM reserves 0x64 bytes: +8 zero components (3x u16),
     * +16 unit components (3x s32), +28 construction record (0x48 bytes). */
    mark = ds_stack_mark();
    scratch = ds_stack_alloc(0x64u);
    zeros = scratch + 8u;
    units = scratch + 16u;
    record = scratch + 28u;

    /* Replace the requested holder slot's prior occupant. */
    if (DS_FIELD_R(ds_ptr, slot_va, 0x4cu) != 0 && replace_existing != 0) {
        game_camera_get();
        related_object = DS_FIELD_R(ds_ptr, slot_va, 0x4cu);
        /* ldr r1,[r0] ; ldr r1,[r1,#8] -> vtable slot 0x08. */
        preserved_value = DS_VCALL(related_object, 0x8u,
                                   s32 (*)(ds_ptr), related_object);
        DS_FIELD_R(s32, related_object, 8u) |= PRIOR_ENTITY_FLAG;
        DS_FIELD_W(ds_ptr, slot_va, 0x4cu, 0);
    }

    entity = func_0205e80c(ENTITY_BYTES, 0, ENTITY_ALIGNMENT);
    if (entity != 0) {
        DS_FIELD_W(s32, units, 0u, CONSTRUCTION_UNIT_COMPONENT);
        DS_FIELD_W(s32, units, 4u, CONSTRUCTION_UNIT_COMPONENT);
        DS_FIELD_W(s32, units, 8u, CONSTRUCTION_UNIT_COMPONENT);
        DS_FIELD_W(u16, zeros, 0u, 0);
        DS_FIELD_W(u16, zeros, 2u, 0);
        DS_FIELD_W(u16, zeros, 4u, 0);
        func_020accac(record, (ds_ptr) source_position, zeros, units);
        entity = game_actor_init_playable(entity, 1, entity_selector, (s8) slot_index, 0, record);
    }

    if (func_0204a880(entity + 0x5ceu) != 0) {
        func_0202c498(entity + 0x5e0u, AUXILIARY_A_DISABLED);
        func_0202c500(entity + 0x5e0u, AUXILIARY_B_DISABLED);
    } else {
        selector = DS_FIELD_R(u8, entity, 0x6bbu);
        /* ldrb r1,[r1,r2,lsl #2]: byte table indexed by selector << 2. */
        func_0202c498(entity + 0x5e0u,
                      (s8) DS_FIELD_R(u8, DS_ADDR(data_020ee898), (u32) selector << 2));
        func_0202c500(entity + 0x5e0u,
                      DS_FIELD_R(u8, DS_ADDR(data_020ee899), (u32) selector << 2));
        related_object = DS_FIELD_R(ds_ptr, entity, 0x5fcu);
        if (related_object != 0) {
            DS_FIELD_W(u8, related_object, 0xau, 0);
        }
    }

    auxiliary_selector = 0;
    selector = DS_FIELD_R(u8, entity, 0x6bbu);
    if (DS_PTR(Entry, DS_ADDR(data_020ef57c))[selector].auxiliary_selector == 2) {
        if (DS_FIELD_R(u8, DS_ADDR(data_020ff064),
                       (u32) (selector - SPECIAL_ENTITY_BASE) * SPECIAL_ENTITY_STRIDE) == 0) {
            auxiliary_selector = 1;
        }
    }
    func_0202c440(entity + 0x5e0u, auxiliary_selector);

    use_selected_slot = (DS_GLOBAL(u32, data_027e02a8) & SELECTED_SLOT_MODE) != 0;
    /* ARM: only query slot 0x1c when mode bit 0x40 is set; call
     * func_020aaeb4 then func_020a0370 when slot_index == selected (when bit 0x40
     * is set) or when slot_index == 0 (when bit 0x40 is clear). */
    if (use_selected_slot != 0) {
        manager = DS_GLOBAL(ds_ptr, data_021092f4);
        selected = DS_VCALL(manager, 0x1cu, s32 (*)(ds_ptr), manager);
        if (slot_index == selected) {
            context = game_camera_get();
            game_camera_set_target(context, entity);
        }
    } else if (slot_index == 0) {
        context = game_camera_get();
        game_camera_set_target(context, entity);
    }

    dispatch_setup(entity);

    slot_va = holder + (u32) slot_index * 4u;
    DS_FIELD_W(ds_ptr, slot_va, 0x4cu, entity);
    if (preserved_value != -1) {
        DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, slot_va, 0x4cu), 0x1b4u, preserved_value);
    }

    ds_stack_restore(mark);
    return entity;
}
