/* Converted from lsw2-cpp (func_0201fde0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals keep their observed vtable slots (declarations only).
/* Lowered decl-only C++ vtable class Entity1FDE0 to DS_VCALL */

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    s32 v;} WordArg;

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u16 flag_a : 1;
    u16 flag_b : 1;} UnkFlags;

static inline int sub_flag_b(void *sub) {
    return ((UnkFlags *) ((u8 *) sub + 0x7a))->flag_b;
}

static inline WordArg make_word(s32 v) {
    WordArg r;
    r.v = v;
    return r;
}

/* Radius for func_0200aef8 (3D squared-distance-within-radius test) and the
 * threshold for the x/z distance returned by func_02007eb4. */
enum {
    NEAR_RADIUS = 0x19000
};
enum {
    FAR_DISTANCE = 0x32000
};

/* State machine on the byte at 0x1bc. States 1 and 4 wait until one of the
 * DS_ADDR(data_021027f8)[0x29] objects listed at DS_ADDR(data_0210930c) + 0x4c comes within
 * NEAR_RADIUS of this object's position (0xb0), fire two slot-0x24 actions and
 * advance to 2 / 5. States 2 and 5 (only while flag_b at 0x14e is set) wait
 * until a listed object is farther than FAR_DISTANCE on x/z, fire actions and
 * return to 1 (state 5 also stores 0x190 at 0x218). States 3 and 6 wait for
 * flag_b of the func_02017800(self, 0) object; 3 runs action 0x58 on the
 * object at 0x21c and moves to 4, 6 moves to 1. Always ends in func_02012744. */
void func_0201fde0(ds_ptr self, s32 arg1, ...) {
    u8 i;

    switch (DS_FIELD_R(u8, self, 0x1bc)) {
        case 0:
            break;
        case 1:
            for (i = 0; i < DS_ADDR(data_021027f8)[0x29]; i++) {
                u8 *obj = *(u8 **) (DS_ADDR(data_0210930c) + i * 4 + 0x4c);
                if (obj != 0) {
                    Vec3 pos;
                    pos.x = DS_FIELD_R(s32, obj, 0xb0);
                    pos.y = DS_FIELD_R(s32, obj, 0xb4);
                    pos.z = DS_FIELD_R(s32, obj, 0xb8);
                    if (func_0200aef8(self + 0xb0, &pos, make_word(NEAR_RADIUS)) != 0) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x57, 0, 1, 0);
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x79, 0, 1, 0);
                        DS_FIELD_W(u8, self, 0x1bc, 2);
                        break;
                    }
                }
            }
            break;
        case 2:
            if (((UnkFlags *) (self + 0x14e))->flag_b == 1) {
                for (i = 0; i < DS_ADDR(data_021027f8)[0x29]; i++) {
                    u8 *obj = *(u8 **) (DS_ADDR(data_0210930c) + i * 4 + 0x4c);
                    if (obj != 0) {
                        Vec3 pos;
                        s32 dist;
                        pos.x = DS_FIELD_R(s32, obj, 0xb0);
                        pos.y = DS_FIELD_R(s32, obj, 0xb4);
                        pos.z = DS_FIELD_R(s32, obj, 0xb8);
                        func_02007eb4(&dist, self + 0xb0, &pos);
                        if (dist > FAR_DISTANCE) {
                            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 0, 1, 0);
                            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 0, 1, 0);
                            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x78, 0, 1, 0);
                            DS_FIELD_W(u8, self, 0x1bc, 1);
                            break;
                        }
                    }
                }
            }
            break;
        case 3:
            if (sub_flag_b((u8 *) func_02017800(self, 0) + 0xd4) == 1) {
                ds_ptr other = DS_FIELD_R(ds_ptr, self, 0x21c);
                DS_VCALL(other, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), other, 0x58, 0, 1, 0);
                DS_FIELD_W(u8, self, 0x1bc, 4);
            }
            break;
        case 4:
            for (i = 0; i < DS_ADDR(data_021027f8)[0x29]; i++) {
                u8 *obj = *(u8 **) (DS_ADDR(data_0210930c) + i * 4 + 0x4c);
                if (obj != 0) {
                    Vec3 pos;
                    pos.x = DS_FIELD_R(s32, obj, 0xb0);
                    pos.y = DS_FIELD_R(s32, obj, 0xb4);
                    pos.z = DS_FIELD_R(s32, obj, 0xb8);
                    if (func_0200aef8(self + 0xb0, &pos, make_word(NEAR_RADIUS)) != 0) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x5b, 0, 1, 0);
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x7c, 0, 1, 0);
                        DS_FIELD_W(u8, self, 0x1bc, 5);
                        break;
                    }
                }
            }
            break;
        case 5:
            if (((UnkFlags *) (self + 0x14e))->flag_b == 1) {
                for (i = 0; i < DS_ADDR(data_021027f8)[0x29]; i++) {
                    u8 *obj = *(u8 **) (DS_ADDR(data_0210930c) + i * 4 + 0x4c);
                    if (obj != 0) {
                        Vec3 pos;
                        s32 dist;
                        pos.x = DS_FIELD_R(s32, obj, 0xb0);
                        pos.y = DS_FIELD_R(s32, obj, 0xb4);
                        pos.z = DS_FIELD_R(s32, obj, 0xb8);
                        func_02007eb4(&dist, self + 0xb0, &pos);
                        if (dist > FAR_DISTANCE) {
                            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 0, 1, 0);
                            DS_FIELD_W(u8, self, 0x1bc, 1);
                            DS_FIELD_W(s32, self, 0x218, 0x190);
                            break;
                        }
                    }
                }
            }
            break;
        case 6:
            if (sub_flag_b((u8 *) func_02017800(self, 0) + 0xd4) == 1) {
                DS_FIELD_W(u8, self, 0x1bc, 1);
            }
            break;
    }
    func_02012744(self, arg1);
}
