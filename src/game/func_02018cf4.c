/* Converted from lsw2-cpp (func_02018cf4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Event passed in by func_02019450; only the two virtual slots used here are known.
/* Lowered decl-only C++ vtable class Ev to DS_VCALL */

typedef struct Vec3 {
    s32 x, y, z;} Vec3;

// 1.0 in the 20.12 fixed-point format (products round with 0x800, then >> 12).
enum {
    FX_ONE = 0x1000
};

// Reads one s16 table entry and multiplies it by 1.0 with rounding (the index parameter holds the result).
static inline s32 trig_entry(u32 i) {
    i = (u32) (((s64) DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)i * 2) * FX_ONE + 0x800) >> 12);
    return (s32) i;
}

// Horizontal unit vector (sin, 0, cos) for a 12-bit table angle.
static inline void dir_u(Vec3 *v, s32 idx) {
    s32 i0 = idx * 2;
    s32 i1 = idx * 2 + 1;
    v->x   = trig_entry(i0);
    v->y   = 0;
    v->z   = trig_entry(i1);
}

// a is the DS address self + 0x60; dir.y is always 0 so the y product is dropped.
static inline s32 vec_dot(ds_ptr a, const Vec3 *b) {
    return (s32) (((s64) DS_FIELD_R(s32, a, 0) * b->x
                 + (s64) DS_FIELD_R(s32, a, 8) * b->z + 0x800) >> 12);
}

void func_02018cf4(ds_ptr self, ds_ptr ev) {
    s32 type = DS_FIELD_R(u16, ev, 0xc);
    s32 dot;
    s32 away;
    u16 flags;

    switch (type) {
        case 1:
        case 2:
            if (DS_FIELD_R(u32, self, 0x1bc) == DS_VCALL(ev, 0x08u, u32 (*)(ds_ptr), ev)) {
                return;
            }
            flags = DS_FIELD_R(u16, ev, 0x1a8);
            if (flags & 0x80) {
                return;
            }
            away = 0;
            if (flags & 0x100) {
                Vec3 dir;
                dir_u(&dir, DS_FIELD_R(u16, ev, 0xca) >> 4);
                dot = vec_dot(self + 0x60, &dir);
                if (dot <= 0) {
                    away = 1;
                }
            }
            if (away) {
                func_02019554(self);
                return;
            }
            if (func_0204a880(ev + 0x5ce) != 0) {
                DS_VCALL(ev, 0x2cu, void (*)(ds_ptr, ds_ptr, u32, u32), ev, self,
                         DS_FIELD_R(u8, self, 0x1c4),
                         DS_FIELD_R(u8, DS_ADDR(data_020f4d13),
                                    (u32)DS_FIELD_R(u8, self, 0x1c3) * 12));
                func_02019554(self);
            } else {
                DS_VCALL(ev, 0x2cu, void (*)(ds_ptr, ds_ptr, u32, u32), ev, self,
                         DS_FIELD_R(u8, self, 0x1c4), 0xc);
                func_02019554(self);
            }
            break;
        case 4:
            func_02019554(self);
            break;
    }
}
