/* Converted from lsw2-cpp (func_02036e28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

/* A halfword-sized argument that the callee reads back as a u16. */
typedef struct {
    u16 v;} HalfWordArg;

/* Halfword at offset 0x14e of the object; bit 1 is the flag tested here. */
typedef struct {
    u16 flag_a : 1;
    u16 flag_b : 1;} UnkFlags;

void func_02036e28(ds_ptr obj) {
    ds_ptr ent = 0;

    if (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, obj, 4), 0xc) == 1) {
        HalfWordArg arg2;
        arg2.v = 0xe38;
        ent    = DS_FIELD_R(ds_ptr, obj, 4);
        func_02018210(DS_FIELD_R(ds_ptr, obj, 4), *(HalfWordArg *) ((u8 *) DS_FIELD_R(ds_ptr, obj, 4) + 0x6b4), arg2);
    }

    switch (DS_FIELD_R(u8, obj, 0xd)) {
        case 0:
            if (!((DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6c3) == 0x28) ||
                  (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6c4) & 4))) {
                if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6c4) & 2) {
                    DS_FIELD_R(ds_ptr, obj, 4)->action(0xc, 0, 1, 0);
                } else {
                    DS_FIELD_R(ds_ptr, obj, 4)->action(0xd, 0, 1, 0);
                }
                func_02004b44(DS_FIELD_R(ds_ptr, obj, 4));
                DS_FIELD_W(u8, obj, 0xd, 1);
                return;
            } else {
                DS_FIELD_R(u8, obj, 0xc) |= 1;
                return;
            }
        case 1:
            if (ent != 0) {
                func_0204a1c4((u8 *) ent + 0x5ce);
                func_0204a400((u8 *) ent + 0x5ce, ent, 0);
                if (DS_FIELD_R(u8, ent, 0x5d7) == 7) {
                    DS_FIELD_W(u8, ent, 0x5d7, 0);
                }
                if (func_0204a530((u8 *) ent + 0x5ce) != 0 || (DS_FIELD_R(u16, ent, 0x5ce) & 0xf0) != 0) {
                    if (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, obj, 4), 0x182) == 0xc) {
                        func_02004b00(DS_FIELD_R(ds_ptr, obj, 4));
                        if (func_02037054(obj) == 0) {
                            func_02005654(DS_FIELD_R(ds_ptr, obj, 4), 0);
                        }
                    } else {
                        if (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, obj, 4), 0x298), 0xae) != 0xd) {
                            func_02004acc(DS_FIELD_R(ds_ptr, obj, 4));
                            if (func_02037054(obj) == 0) {
                                func_02005654(DS_FIELD_R(ds_ptr, obj, 4), 1);
                            }
                        }
                    }
                    if (func_0204a530((u8 *) ent + 0x5ce) != 0) {
                        func_0204a544((u8 *) ent + 0x5ce, ent);
                    }
                    DS_FIELD_R(u8, obj, 0xc) |= 1;
                }
            }
            break;
        default:
            return;
    }

    {
        UnkFlags *flags = (UnkFlags *) ((u8 *) DS_FIELD_R(ds_ptr, obj, 4) + 0x14e);
        if (flags->flag_b == 1) {
            DS_FIELD_R(u8, obj, 0xc) |= 1;
        }
    }
}
