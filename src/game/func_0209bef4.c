/* Converted from lsw2-cpp (func_0209bef4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fixed;
typedef struct {
    Fixed second, first;} Position;
typedef struct {
    u8 pad[0x90];
    ds_ptr line[4];
    ds_ptr name[4];} Obj;
enum {
    SLOT_COUNT              = 4,
    EMPTY_LABEL             = 100,
    ROW_SPACING             = 0x28,
    OBJECT_ROW_START        = 0x20,
    VALUE_ROW_START         = 0x24,
    LABEL_RECORD_BYTES      = 0x18,
    POSITION_FRACTION_BITS  = 12,
    HEADER_FIRST_COMPONENT  = 0xd0000,
    HEADER_SECOND_COMPONENT = 0x8000,
    SLOT_FIRST_COMPONENT    = 0xc000,
    BYTE_MASK               = 0xff,
    HEADER_STRING_ID        = 0x28e,
    VALUE_LABEL_1_ID        = 0x28f,
    VALUE_LABEL_2_ID        = 0x290,
    VALUE_LABEL_3_ID        = 0x291
};

/* Populate the four-slot display from the manager's label IDs and row order.
 * Create the header and per-slot objects, append the shared heading, then
 * append three labels and three signed values for each occupied slot. Empty
 * slots still receive the common per-slot object. The caller-owned text state
 * is advanced through each emission. All game calls are made directly, with
 * the same targets and order as the frozen ARM; pointer-shaped argument words
 * are native ds_ptr values and position components are scalar s32 words.
 * Resource meanings, position axes and the header flag's role are unproved.
 */
void func_0209bef4(ds_ptr self, ds_ptr textState_va) {
    s32 *textState = (textState_va != 0u) ? DS_PTR(s32, textState_va) : NULL;
    u8 slot;
    u32 order;
    s32 slotValue;
    ds_ptr mgr;
    s32 objectIdOrTextY;
    Position header;
    Position slotPosition;
    Position common;
    func_02065600(self + 0x34, 4);
    func_02065658(self + 0x34, self + 0x2c);
    func_0206574c(self + 0x34, 0, -1);
    func_0206653c(0, 6, 5, 3, 4, 7, 0);
    func_0206574c(self + 0x34, 6, -1);
    *textState = func_02065be8(self + 0x34, *textState, 0x80, 8, game_text_decode_string(HEADER_STRING_ID), 1);
    func_02065600(self + 0x34, 2);
    func_02065658(self + 0x34, self + 0x2c);
    func_0206574c(self + 0x34, 0, -1);
    func_0206653c(0, 6, 5, 3, 4, 7, 0);
    header.second.v = HEADER_SECOND_COMPONENT;
    header.first.v  = HEADER_FIRST_COMPONENT;
    func_0201ad50(self + 0xb4, 1,
                  DS_ADDR(data_020f7728) + 6u, header.first.v, header.second.v, 0,
                  (ds_ptr) DS_GLOBAL(s32, data_027e02a4));
    {
        ds_ptr headerChild = DS_FIELD_R(ds_ptr, self, 0xb4);
        DS_FIELD_W(u32, headerChild, 8u, DS_FIELD_R(u32, headerChild, 8u) | 8u);
        func_0201b2b8(headerChild, 0x36a, 0);
    }
    mgr = DS_FIELD_R(ds_ptr, DS_ADDR(data_02107860), 0u);
    common.first.v = SLOT_FIRST_COMPONENT;
    /* The permutation chooses each slot's displayed row. */
    for (slot = 0; slot < SLOT_COUNT; slot++) {
        for (order = 0; order < SLOT_COUNT; order = (order + 1) & BYTE_MASK) {
            if ((u32) slot == DS_FIELD_R(u8, mgr, 0x30u + order)) {
                break;
            }
        }
        slotValue = (s32) DS_FIELD_R(u8, mgr, 0x2cu + (u32) slot);
        if (slotValue != EMPTY_LABEL) {
            /* Keep the signed index conversion for this position component. */
            slotPosition.second.v = ((s32) order * ROW_SPACING + OBJECT_ROW_START) << POSITION_FRACTION_BITS;
            slotPosition.first.v  = SLOT_FIRST_COMPONENT;
            func_0201ad50(self + 0xa0u + (u32) slot * 4u,
                          (ds_ptr) (slot + 7),
                          DS_ADDR(data_020ef57c) + (u32) slotValue * LABEL_RECORD_BYTES + 8u,
                          slotPosition.first.v, slotPosition.second.v, 0,
                          (ds_ptr) DS_GLOBAL(s32, data_027e02a4));
        } else {
            DS_FIELD_W(ds_ptr, self, 0xa0u + (u32) slot * 4u, 0u);
        }
        if (slot < 2) {
            objectIdOrTextY = slot + 3;
            func_02055ba4(0xf52, slot << 5, objectIdOrTextY << 4, 0x10,
                          DS_GLOBAL(s32, data_027e02a4));
        } else {
            objectIdOrTextY = slot + 3;
            func_02055ba4(0xf52, (slot + 1) << 5, objectIdOrTextY << 4, 0x10,
                          DS_GLOBAL(s32, data_027e02a4));
        }
        {
            common.second.v = (order * ROW_SPACING + OBJECT_ROW_START) << POSITION_FRACTION_BITS;
            func_0201ad50(self + 0x90u + (u32) slot * 4u,
                          (ds_ptr) objectIdOrTextY,
                          DS_ADDR(data_020f7720) + 2u,
                          common.first.v, common.second.v, 1,
                          (ds_ptr) DS_GLOBAL(s32, data_027e02a4));
        }
        if (slotValue != EMPTY_LABEL) {
            slotValue       = func_0209bc04(mgr, slot);
            objectIdOrTextY = (order + 1) * ROW_SPACING;
            *textState = func_02065be8(self + 0x34, *textState, 0x34, objectIdOrTextY, game_text_decode_string(VALUE_LABEL_1_ID), 0);
            *textState = func_02065be8(self + 0x34, *textState, 0x7f, objectIdOrTextY, game_text_decode_string(VALUE_LABEL_2_ID), 0);
            *textState = func_02065be8(self + 0x34, *textState, 0xbb, objectIdOrTextY, game_text_decode_string(VALUE_LABEL_3_ID), 0);
            func_02065600(self + 0x34, 4);
            /* Reuse the row index as the numeric text Y coordinate. */
            order = (s32) order * ROW_SPACING + VALUE_ROW_START;
            func_0209c2f0((s32) self, textState_va, slotValue, 0x66, (s32) order);
            func_0209c2f0((s32) self, textState_va,
                          DS_FIELD_R(s16, mgr, (u32) slot * 2u + 0x1cu), 0xa7, (s32) order);
            func_0209c2f0((s32) self, textState_va,
                          DS_FIELD_R(s16, mgr, (u32) slot * 2u + 0x24u), 0xed, (s32) order);
            func_0206574c(self + 0x34, 0, -1);
            func_02065600(self + 0x34, 2);
        }
    }
}
