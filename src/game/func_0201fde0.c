/* Converted from lsw2-cpp (func_0201fde0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Radius for func_0200aef8 (squared-distance-within-radius test) and the
 * threshold for the distance returned by func_02007eb4. */
enum {
    NEAR_RADIUS = 0x19000
};
enum {
    FAR_DISTANCE = 0x32000
};

/* bit 1 (flag_b) of the halfword at the given DS address. */
static inline s32 flag_b_at(ds_ptr addr) {
    return (s32)((DS_FIELD_R(u16, addr, 0) >> 1) & 1u);
}

/* State machine on the byte at 0x1bc. States 1 and 4 wait until one of the
 * DS_ADDR(data_021027f8)[0x29] objects listed at DS_ADDR(data_0210930c) + 0x4c
 * comes within NEAR_RADIUS of this object's position (0xb0), fire two slot-0x24
 * actions and advance to 2 / 5. States 2 and 5 (only while flag_b at 0x14e is
 * set) wait until a listed object is farther than FAR_DISTANCE, fire actions
 * and return to 1 (state 5 also stores 0x190 at 0x218). States 3 and 6 wait for
 * flag_b of the func_02017800(self, 0) object; 3 runs action 0x58 on the object
 * at 0x21c and moves to 4, 6 moves to 1. Always ends in func_02012744. */
void func_0201fde0(ds_ptr self, s32 arg1, ...) {
    u8 i;

    switch (DS_FIELD_R(u8, self, 0x1bc)) {
        case 0:
            break;
        case 1:
            for (i = 0; i < DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29); i++) {
                ds_ptr obj = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + (u32)i * 4u, 0x4c);
                if (obj != 0) {
                    ds_ptr mark = ds_stack_mark();
                    ds_ptr pos = ds_stack_alloc(12);
                    DS_FIELD_W(s32, pos, 0, DS_FIELD_R(s32, obj, 0xb0));
                    DS_FIELD_W(s32, pos, 4, DS_FIELD_R(s32, obj, 0xb4));
                    DS_FIELD_W(s32, pos, 8, DS_FIELD_R(s32, obj, 0xb8));
                    if (func_0200aef8(self + 0xb0, pos, NEAR_RADIUS) != 0) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x57, 0, 1, 0);
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x79, 0, 1, 0);
                        DS_FIELD_W(u8, self, 0x1bc, 2);
                        ds_stack_restore(mark);
                        break;
                    }
                    ds_stack_restore(mark);
                }
            }
            break;
        case 2:
            if (flag_b_at(self + 0x14eu) == 1) {
                for (i = 0; i < DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29); i++) {
                    ds_ptr obj = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + (u32)i * 4u, 0x4c);
                    if (obj != 0) {
                        ds_ptr mark = ds_stack_mark();
                        ds_ptr dist = ds_stack_alloc(4);
                        ds_ptr pos = ds_stack_alloc(12);
                        DS_FIELD_W(s32, pos, 0, DS_FIELD_R(s32, obj, 0xb0));
                        DS_FIELD_W(s32, pos, 4, DS_FIELD_R(s32, obj, 0xb4));
                        DS_FIELD_W(s32, pos, 8, DS_FIELD_R(s32, obj, 0xb8));
                        func_02007eb4(dist, self + 0xb0, pos);
                        if (DS_FIELD_R(s32, dist, 0) > FAR_DISTANCE) {
                            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 0, 1, 0);
                            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 0, 1, 0);
                            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x78, 0, 1, 0);
                            DS_FIELD_W(u8, self, 0x1bc, 1);
                            ds_stack_restore(mark);
                            break;
                        }
                        ds_stack_restore(mark);
                    }
                }
            }
            break;
        case 3:
            if (flag_b_at((ds_ptr)func_02017800((s32)self, 0) + 0xd4u) == 1) {
                ds_ptr other = DS_FIELD_R(ds_ptr, self, 0x21c);
                DS_VCALL(other, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), other, 0x58, 0, 1, 0);
                DS_FIELD_W(u8, self, 0x1bc, 4);
            }
            break;
        case 4:
            for (i = 0; i < DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29); i++) {
                ds_ptr obj = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + (u32)i * 4u, 0x4c);
                if (obj != 0) {
                    ds_ptr mark = ds_stack_mark();
                    ds_ptr pos = ds_stack_alloc(12);
                    DS_FIELD_W(s32, pos, 0, DS_FIELD_R(s32, obj, 0xb0));
                    DS_FIELD_W(s32, pos, 4, DS_FIELD_R(s32, obj, 0xb4));
                    DS_FIELD_W(s32, pos, 8, DS_FIELD_R(s32, obj, 0xb8));
                    if (func_0200aef8(self + 0xb0, pos, NEAR_RADIUS) != 0) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x5b, 0, 1, 0);
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x7c, 0, 1, 0);
                        DS_FIELD_W(u8, self, 0x1bc, 5);
                        ds_stack_restore(mark);
                        break;
                    }
                    ds_stack_restore(mark);
                }
            }
            break;
        case 5:
            if (flag_b_at(self + 0x14eu) == 1) {
                for (i = 0; i < DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29); i++) {
                    ds_ptr obj = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + (u32)i * 4u, 0x4c);
                    if (obj != 0) {
                        ds_ptr mark = ds_stack_mark();
                        ds_ptr dist = ds_stack_alloc(4);
                        ds_ptr pos = ds_stack_alloc(12);
                        DS_FIELD_W(s32, pos, 0, DS_FIELD_R(s32, obj, 0xb0));
                        DS_FIELD_W(s32, pos, 4, DS_FIELD_R(s32, obj, 0xb4));
                        DS_FIELD_W(s32, pos, 8, DS_FIELD_R(s32, obj, 0xb8));
                        func_02007eb4(dist, self + 0xb0, pos);
                        if (DS_FIELD_R(s32, dist, 0) > FAR_DISTANCE) {
                            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 0, 1, 0);
                            DS_FIELD_W(u8, self, 0x1bc, 1);
                            DS_FIELD_W(s32, self, 0x218, 0x190);
                            ds_stack_restore(mark);
                            break;
                        }
                        ds_stack_restore(mark);
                    }
                }
            }
            break;
        case 6:
            if (flag_b_at((ds_ptr)func_02017800((s32)self, 0) + 0xd4u) == 1) {
                DS_FIELD_W(u8, self, 0x1bc, 1);
            }
            break;
    }
    func_02012744(self, arg1);
}
