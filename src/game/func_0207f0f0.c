/* Converted from lsw2-cpp (func_0207f0f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Flag word of an entity; the original code tests bit 1 of it.
typedef struct {
    u16 bit0 : 1;
    u16 bit1 : 1;} EntityFlags;

// The owner object keeps its entity in the word at offset 0x3c.
#define OWNER_ENTITY(o) (*(ds_ptr *) ((s8 *) (o) + 0x3c))

s32 func_0207f0f0(ds_ptr o) {
    s32 *p;
    s32 res;

    if (OWNER_ENTITY(o) == 0) {
        if (DS_FIELD_R(s32, o, 0x30) < DS_FIELD_R(s32, o, 0x34)) {
            DS_FIELD_W(s32, o, 0x30, DS_FIELD_R(s32, o, 0x30) + 1);
            func_02066118(DS_FIELD_R(s32, o, 8), 2, 1, 0x1e);
            func_02066118(DS_FIELD_R(s32, o, 8), 2, 2, 0x1e);
            func_020661b4(DS_FIELD_R(s32, o, 8), DS_FIELD_R(s32, o, 0x30));
            p                         = func_02066708(0x241);
            DS_FIELD_W(s32, o, 0x2c, func_02065be8(DS_FIELD_R(s32, o, 8), 0xf0, 0x80, 0xa, (s32) p, 1));
            if (DS_FIELD_R(s32, o, 0x30) >= DS_FIELD_R(s32, o, 0x34) || DS_FIELD_R(s32, o, 0x30) >= 10) {
                return 0;
            }
        }
        return 1;
    }

    if (((EntityFlags *) &DS_FIELD_R(u16, OWNER_ENTITY(o), 0x14e))->bit1 == 1 &&
        DS_FIELD_R(s32, o, 0x30) < DS_FIELD_R(s32, o, 0x34)) {
        DS_FIELD_W(s32, o, 0x30, DS_FIELD_R(s32, o, 0x30) + 1);
        func_02066118(DS_FIELD_R(s32, o, 8), 2, 1, 0x1e);
        func_02066118(DS_FIELD_R(s32, o, 8), 2, 2, 0x1e);
        func_020661b4(DS_FIELD_R(s32, o, 8), DS_FIELD_R(s32, o, 0x30));
        p                         = func_02066708(0x241);
        DS_FIELD_W(s32, o, 0x2c, func_02065be8(DS_FIELD_R(s32, o, 8), 0xf0, 0x80, 0xa, (s32) p, 1));
        OWNER_ENTITY(o)->action(DS_FIELD_R(s32, o, 0x30) + 0xe4, 0, 1, 0);
        OWNER_ENTITY(o)->action(DS_FIELD_R(s32, o, 0x30) + 0x79, 0, 1, 0);
        if (DS_FIELD_R(s32, o, 0x30) >= DS_FIELD_R(s32, o, 0x34) || DS_FIELD_R(s32, o, 0x30) >= 10) {
            res = 0;
        } else {
            res = 1;
        }
        return res;
    }
    return 1;
}
