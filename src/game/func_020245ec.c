/* Converted from lsw2-cpp (func_020245ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

/* By-value argument kept in the register save area (variadic tail). */
typedef struct {
    s32 v;} UnkVal;

typedef struct {
    u32 p;
    u32 q;} Slot;

typedef struct {
    u16 flag_a : 1;
    u16 flag_b : 1;} UnkFlags;

/*
 * Per-frame update of a state machine kept in the byte at 0x1bc.
 * Forces state 6 when byte 0x214 is 0x19..0x1b, drops the object linked at
 * 0x238 (and its count at 0x236) once that object's flags hit mask 0x802,
 * then runs the current state; the 8-byte slots at 0x220 (count at 0x230)
 * decide between states 7 and 5. Always ends by forwarding to func_02012744.
 */
void func_020245ec(ds_ptr obj, s32 arg1, ...) {
    if ((u32) (DS_FIELD_R(u8, obj, 0x214) - 0x19) <= 2) {
        DS_FIELD_W(u8, obj, 0x1bc, 6);
    }
    if (DS_FIELD_R(u32, obj, 0x238) != 0) {
        if (DS_FIELD_R(u32, DS_FIELD_R(u32, obj, 0x238), 8) & 0x802) {
            DS_FIELD_W(u32, obj, 0x238, 0);
            DS_FIELD_W(u8, obj, 0x236, 0);
        }
    }
    switch (DS_FIELD_R(u8, obj, 0x1bc)) {
        case 0:
            DS_FIELD_W(u8, obj, 0x1bc, 1);
            break;
        case 1:
        case 7:
            func_020249a0(obj);
            break;
        case 2:
            if (DS_FIELD_R(u16, obj, 0x212) == 0x2b) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 4);
                DS_FIELD_W(s16, obj, 0x234, func_02062a7c(5, 0xf));
            } else {
                func_02024b20(obj);
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 4);
                DS_FIELD_W(s16, obj, 0x234, func_02062a7c(0x2d, 0x5a));
            }
            break;
        case 4:
            if (DS_FIELD_R(u16, obj, 0x212) == 0x2b) {
                if (DS_PTR(UnkFlags, obj + 0x14e)->flag_b == 1) {
                    s16 t                        = DS_FIELD_R(s16, obj, 0x234);
                    DS_FIELD_W(s16, obj, 0x234, t - 1);
                    if (t == 0) {
                        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 1);
                        DS_FIELD_W(u8, obj, 0x1bc, 5);
                    } else if (DS_FIELD_R(s16, obj, 0x234) == 3) {
                        if (DS_FIELD_R(u8, obj, 0x236) != 0) {
                            func_02024e10(obj, DS_FIELD_R(ds_ptr, obj, 0x238), (DS_FIELD_R(u8, obj, 0x236) & 1) != 0);
                            DS_FIELD_W(u8, obj, 0x236, DS_FIELD_R(u8, obj, 0x236) - 1);
                            if ((DS_FIELD_R(u8, obj, 0x236) & 0xff) == 0) {
                                DS_FIELD_W(u32, obj, 0x238, 0);
                            } else {
                                DS_FIELD_R(s16, obj, 0x234) += 8;
                            }
                        } else {
                            func_02024b20(obj);
                        }
                    }
                }
            } else {
                if (DS_PTR(UnkFlags, obj + 0x14e)->flag_b == 1) {
                    s16 t                        = DS_FIELD_R(s16, obj, 0x234);
                    DS_FIELD_W(s16, obj, 0x234, t - 1);
                    if (t == 0) {
                        u32 entry;
                        s32 all_set = 1; /* cleared when any slot holds no object */
                        s32 i;
                        s32 count = DS_FIELD_R(u8, obj, 0x230);
                        for (i = 0; i < count; i++) {
                            entry = DS_PTR(Slot, obj + 0x220)[i].p;
                            if (entry != 0) {
                                entry -= 4; /* non-null pointer moved back 4 bytes (cast pattern) */
                            }
                            if (entry == 0) {
                                all_set = 0;
                            }
                        }
                        if (all_set != 0) {
                            DS_FIELD_W(u8, obj, 0x1bc, 7);
                        } else {
                            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 1);
                            DS_FIELD_W(u8, obj, 0x1bc, 5);
                        }
                    }
                }
            }
            break;
        case 5:
            if (DS_PTR(UnkFlags, obj + 0x14e)->flag_b == 1) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 1, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 1);
            }
            break;
    }
    func_02012744(obj, arg1);
}
