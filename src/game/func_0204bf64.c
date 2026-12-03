/* Converted from lsw2-cpp (func_0204bf64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// The owner object keeps its entity in the word at offset 4.
#define OWNER_ENTITY(o) (*(ds_ptr *) ((s8 *) (o) + 4))

// Flag word of the entity; the original code tests bit 1 of it.
typedef struct {
    u16 bit0 : 1;
    u16 bit1 : 1;} EntityFlags;

#define ENTITY_FLAG1(e) (((EntityFlags *) &DS_FIELD_R(u16, e, 0x14e))->bit1)

void func_0204bf64(ds_ptr o) {
    u32 flags;

    switch (DS_FIELD_R(u8, o, 0xd)) {
        case 0:
            flags = DS_FIELD_R(u32, OWNER_ENTITY(o), 0x1b8);
            if ((flags & 0x100) && (DS_FIELD_R(u32, o, 0x10) != 0)) {
                func_020b95bc(0x4c, (s32) OWNER_ENTITY(o));
                OWNER_ENTITY(o)->action(0x42, 0, 1, 0);
                func_02004b78(DS_FIELD_R(u32, o, 0x10), 0x1f);
                DS_FIELD_W(u8, o, 0xd, 1);
                if (DS_FIELD_R(u8, OWNER_ENTITY(o), 0x5da) != DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a)) {
                    return;
                }
                func_020aa8f0((s32) func_020aaeb4(), DS_FIELD_R(u32, o, 0x10) + 0xb0, 5, 0, 0xff, 0);
            } else {
                if ((flags & 0x1000) && (DS_FIELD_R(u32, o, 0x10) != 0)) {
                    OWNER_ENTITY(o)->action(0x55, 0, 1, 0);
                    DS_FIELD_W(u8, o, 0xd, 1);
                    if (DS_FIELD_R(u8, OWNER_ENTITY(o), 0x5da) != DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a)) {
                        return;
                    }
                    func_020aa8f0((s32) func_020aaeb4(), DS_FIELD_R(u32, o, 0x10) + 0xb0, 5, 0, 0xff, 0);
                } else {
                    DS_FIELD_W(u8, OWNER_ENTITY(o), 0x1ad, 0);
                    DS_FIELD_W(u8, o, 0xc, DS_FIELD_R(u8, o, 0xc) | 1);
                }
            }
            break;
        case 1:
            if (ENTITY_FLAG1(OWNER_ENTITY(o)) == 1) {
                if (DS_FIELD_R(u32, OWNER_ENTITY(o), 0x1b8) & 0x1000) {
                    func_02004b78(DS_FIELD_R(u32, o, 0x10), 0x1f);
                }
                DS_FIELD_W(u8, OWNER_ENTITY(o), 0x1ad, 0);
                DS_FIELD_W(u8, o, 0xc, DS_FIELD_R(u8, o, 0xc) | 1);
            }
            break;
    }
}
