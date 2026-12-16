/* Converted from lsw2-cpp (func_0201e95c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Actor0201e95c to DS_VCALL */

enum {
    PROXIMITY_RADIUS = 0x12000, // radius handed to the XZ distance test
    LOOKUP_TYPE_ID   = 0x37,    // value matched against byte 0x6bb by func_020931b0
    WAIT_FRAMES      = 0x14,    // countdown loaded into field 0x21c
    STATUS_MASK      = 0x802,   // bits tested in the found object's word 0x08
};

// Per-frame update for an object driven by a small state machine in byte 0x1bc
// (states 0, 1, 3, 5, 6 handled; others fall through). Every path ends in the
// shared update tail func_02010384 with the forwarded argument.
//  - state 0: once byte 0x1d8 (signed) reaches byte 0x1dc, scan the object table
//    (count at DS_ADDR(data_021027f8)+0x29, entries at DS_ADDR(data_0210930c)+0x4c); the first entry
//    whose position (+0xb0) lies within PROXIMITY_RADIUS of ours in the XZ plane
//    (func_0201eec4 compares the squared x/z distance with radius squared) fires
//    virtual slot 0x24 with 0x56, moves to state 1 and calls func_020b8f70(0xba, 0).
//  - state 1: when bit 1 of halfword 0x14e is set, fire slot 0x24 (0x58, plus
//    0x8b if halfword 0x212 is 0xa7), optionally set bit 21 / clear bit 0 of word
//    0x08, then go to state 4.
//  - state 3: set bit 0 / clear bit 21 of word 0x08; when bit 1 of 0x14e is set,
//    pick state 6 (start the WAIT_FRAMES countdown, write 0xf4 into the object
//    found by func_020931b0), state 5 (fire slot 0x24 with 0x5c) or state 0.
//  - state 5: back to state 0 when bit 1 of 0x14e is set.
//  - state 6: count field 0x21c down; when it expires, go to state 4 if the found
//    object has any STATUS_MASK bit set, else to state 1 firing slot 0x24 with 0x5a.
void func_0201e95c(ds_ptr obj, s32 arg1, ...) {
    switch (DS_FIELD_R(u8, obj, 0x1bc)) {
        case 0: {
            u32 i;
            if (DS_FIELD_R(s8, obj, 0x1d8) < DS_FIELD_R(u8, obj, 0x1dc)) {
                break;
            }
            {
                ds_ptr mark = ds_stack_mark();
                ds_ptr other_pos = ds_stack_alloc(3u * 4u);
                for (i = 0; i < (u32) DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29); i++) {
                    ds_ptr other = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + (u32) i * 4u, 0x4c);
                    if (other != 0) {
                        DS_FIELD_W(s32, other_pos, 0, DS_FIELD_R(s32, other, 0xb0));
                        DS_FIELD_W(s32, other_pos, 4, DS_FIELD_R(s32, other, 0xb4));
                        DS_FIELD_W(s32, other_pos, 8, DS_FIELD_R(s32, other, 0xb8));
                        if (func_0201eec4(obj + 0xb0u, other_pos, PROXIMITY_RADIUS) != 0) {
                            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
                            DS_FIELD_W(u8, obj, 0x1bc, 1);
                            game_audio_play_sfx(0xba, 0);
                            break;
                        }
                    }
                }
                ds_stack_restore(mark);
            }
            break;
        }
        case 1:
            if (((u32) DS_FIELD_R(u16, obj, 0x14e) << 30 >> 31) != 1 /* bit 1 */) {
                break;
            }
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 1);
            if (DS_FIELD_R(u16, obj, 0x212) == 0xa7) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 0, 1, 0);
            }
            if (DS_FIELD_R(u8, obj, 0x218) != 0) {
                DS_FIELD_W(u32, obj, 8, (DS_FIELD_R(u32, obj, 8) | 0x200000) & ~1);
            }
            DS_FIELD_W(u8, obj, 0x1bc, 4);
            break;
        case 3:
            DS_FIELD_W(u32, obj, 8, (DS_FIELD_R(u32, obj, 8) | 1) & ~0x200000u);
            if (((u32) DS_FIELD_R(u16, obj, 0x14e) << 30 >> 31) != 1) {
                break;
            }
            if (DS_FIELD_R(u8, obj, 0x216) != 0) {
                if (DS_FIELD_R(u8, obj, 0x217) != 0) {
                    ds_ptr p = func_020931b0((s32) DS_ADDR(data_0210930c), LOOKUP_TYPE_ID);
                    if (p != 0) {
                        DS_FIELD_W(u8, p, 0x6be, 0xf4);
                    }
                    DS_FIELD_W(s32, obj, 0x21c, WAIT_FRAMES);
                    DS_FIELD_W(u8, obj, 0x1bc, 6);
                } else {
                    DS_FIELD_W(u8, obj, 0x1bc, 5);
                    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5c, 0, 1, 0);
                }
            } else {
                DS_FIELD_W(u8, obj, 0x1bc, 0);
            }
            break;
        case 5:
            if (((u32) DS_FIELD_R(u16, obj, 0x14e) << 30 >> 31) == 1) {
                DS_FIELD_W(u8, obj, 0x1bc, 0);
            }
            break;
        case 6: {
            s32 frames_left = DS_FIELD_R(s32, obj, 0x21c);
            ds_ptr p;
            DS_FIELD_W(s32, obj, 0x21c, frames_left - 1);
            if (frames_left != 0) {
                break;
            }
            p = func_020931b0((s32) DS_ADDR(data_0210930c), LOOKUP_TYPE_ID);
            if (p != 0) {
                if ((DS_FIELD_R(u32, p, 8) & STATUS_MASK) != 0) {
                    DS_FIELD_W(u8, obj, 0x1bc, 4);
                    break;
                }
            }
            DS_FIELD_W(u8, obj, 0x1bc, 1);
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5a, 0, 1, 1);
            break;
        }
    }
    func_02010384(obj, arg1);
}
