/* Converted from lsw2-cpp (func_02091b88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Entry {
    u8 pad[2];
    u8 auxiliary_selector;
    u8 pad2[0x15];
 Entry;
}
/* Lowered decl-only C++ vtable class Obj to DS_VCALL */

static inline void dispatch_setup(ds_ptr o) {
    DS_VCALL(o, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), o, 0, 1, 1, 0);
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

typedef struct Holder {
    u8 pad[0x4C];
    ds_ptr slots[4];} Holder;

/* Create an entity in the requested holder slot, optionally replacing its prior
 * occupant. Callers pass a position vector and an entity selector; the returned
 * pointer is also installed in the slot. Replacement preserves the value returned
 * by the old entity's slot-0x08 method, marks that entity with flag 2, and detaches
 * it from the holder before construction. The preserved value becomes the new
 * entity's field at +0x1B4; the method and field's precise purpose remain unknown.
 *
 * Configure the new entity's auxiliary objects from its type tables, select it in
 * the shared manager when this slot is active, then invoke its slot-0x24 setup
 * method. The caller must provide a valid slot and usable allocation; subsequent
 * setup dereferences the allocation even if the allocation helper returned NULL.
 */
ds_ptr func_02091b88(ds_ptr holder, s32 slot_index, s32 entity_selector, s32 source_position, u8 replace_existing) {
    u16 zero_components[3];
    s32 unit_components[3];
    u8 construction_record[0x48];
    s32 preserved_value;
    void *entity;
    s32 use_selected_slot;
    s32 auxiliary_selector;
    ds_ptr related_object;

    preserved_value = -1;
    if (holder->slots[slot_index] != NULL && replace_existing != 0) {
        func_020aaeb4();
        related_object  = holder->slots[slot_index];
        preserved_value = DS_FIELD_R(ds_ptr, *(void **) related_object, 8)(related_object);
        related_object  = holder->slots[slot_index];
        DS_FIELD_R(s32, related_object, 8) |= PRIOR_ENTITY_FLAG;
        holder->slots[slot_index] = NULL;
    }
    entity = func_0205e80c(ENTITY_BYTES, 0, ENTITY_ALIGNMENT);
    if (entity != NULL) {
        unit_components[0] = CONSTRUCTION_UNIT_COMPONENT;
        unit_components[1] = CONSTRUCTION_UNIT_COMPONENT;
        unit_components[2] = CONSTRUCTION_UNIT_COMPONENT;
        zero_components[0] = 0;
        zero_components[1] = 0;
        zero_components[2] = 0;
        func_020accac(construction_record, source_position, zero_components, unit_components);
        entity = func_0200d6f4(entity, 1, entity_selector, slot_index, 0, construction_record);
    }
    if (func_0204a880((u8 *) entity + 0x5CE) != 0) {
        func_0202c498((u8 *) entity + 0x5E0, AUXILIARY_A_DISABLED);
        func_0202c500((u8 *) entity + 0x5E0, AUXILIARY_B_DISABLED);
    } else {
        func_0202c498((u8 *) entity + 0x5E0, DS_ADDR(data_020ee898)[DS_FIELD_R(u8, entity, 0x6BB) * 4]);
        func_0202c500((u8 *) entity + 0x5E0, DS_ADDR(data_020ee899)[DS_FIELD_R(u8, entity, 0x6BB) * 4]);
        related_object = DS_FIELD_R(ds_ptr, entity, 0x5FC);
        if (related_object != NULL) {
            DS_FIELD_W(u8, related_object, 0xA, 0);
        }
    }
    /* The base table selects which entities use the secondary table's zero test
     * to choose auxiliary configuration 1 instead of 0. */
    auxiliary_selector = 0;
    if (DS_ADDR(data_020ef57c)[DS_FIELD_R(u8, entity, 0x6BB)].auxiliary_selector == 2) {
        if (DS_ADDR(data_020ff064)[(DS_FIELD_R(u8, entity, 0x6BB) - SPECIAL_ENTITY_BASE) * SPECIAL_ENTITY_STRIDE] == 0) {
            auxiliary_selector = 1;
        }
    }
    func_0202c440((u8 *) entity + 0x5E0, auxiliary_selector);
    /* Mode bit 0x40 selects the global slot query; otherwise slot zero is active. */
    use_selected_slot = (DS_GLOBAL(u32, data_027e02a8) & SELECTED_SLOT_MODE) != 0;
    if ((use_selected_slot != 0 && slot_index == DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_021092f4), 0x1C)(DS_GLOBAL(ds_ptr, data_021092f4))) ||
        (use_selected_slot == 0 && slot_index == 0)) {
        func_020a0370(func_020aaeb4(), entity);
    }
    dispatch_setup((ds_ptr) entity);
    holder->slots[slot_index] = entity;
    if (preserved_value != -1) {
        DS_FIELD_W(s32, holder->slots[slot_index], 0x1B4, preserved_value);
    }
    return entity;
}
