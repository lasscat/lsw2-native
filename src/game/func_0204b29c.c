/* Converted from lsw2-cpp (func_0204b29c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

typedef struct Vec3 {
    s32 x, y, z;} Vec3;

typedef struct Owner {
    u8 pad0[0xF4];
    u8 sub[0x2C];
    s32 field120;
    u8 pad124[0x1AD - 0x124];
    u8 field1ad;} Owner;

typedef struct Msg {
    u8 pad0[4];
    ds_ptr obj;
    u8 pad8[4];
    u8 flags_c;
    u8 padd[3];
    ds_ptr owner;
    u8 pad14[0x40 - 0x14];
    Vec3 pos;
    u8 field_4c;} Msg;

typedef struct Globals {
    u8 pad[0x2A];
    u8 field_2a;} Globals;

static inline int vec_differs(Vec3 *a, Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_set(Vec3 *dst, Vec3 *src) {
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

void func_0204b29c(ds_ptr arg0) {
    ds_ptr obj = arg0->obj;
    volatile s16 vb;
    volatile s16 va;
    u8 buf[28];

    DS_FIELD_R(u32, obj, 8) &= ~0x800000;
    DS_FIELD_R(u32, arg0->obj, 8) &= ~0x2000000;
    vb = 0;
    va = 0;
    if (DS_FIELD_R(u16, obj, 0xC8) != 0) {
        DS_FIELD_W(u16, obj, 0xC8, 0);
        DS_FIELD_W(u8, obj, 0xD0, 1);
    }
    if (vec_differs((Vec3 *) ((s8 *) obj + 0xB0), &arg0->pos)) {
        vec_set((Vec3 *) ((s8 *) obj + 0xB0), &arg0->pos);
        DS_FIELD_W(u8, obj, 0xD1, 1);
    }
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 1, 1, 0);
    if (DS_FIELD_R(u8, obj, 0x5DA) == DS_GLOBAL(Globals, data_021027f8).field_2a) {
        if (DS_GLOBAL(u32, data_027e02a8) & 0x40) {
            buf[0] = DS_GLOBAL(Globals, data_021027f8).field_2a;
            func_020b04f0(DS_ADDR(data_0210794c), 0x45, &buf[0], 0xFF);
        } else {
            func_020a99bc(func_020aaeb4(), arg0->field_4c);
        }
    }
    if (arg0->owner != NULL) {
        arg0->owner->field1ad = 0;
    }
    DS_FIELD_R(u32, obj, 8) &= ~0x2000;
    DS_FIELD_W(u8, obj, 0x6BA, 0);
    arg0->owner->field120       = 0;
    func_020c3c34(&arg0->owner->sub, 0, 0, 6, 2);
    u8 f = DS_FIELD_R(u8, obj, 0x6C4);
    if ((f & 4) || (!(f & 1) && !(f & 2))) {
        func_0200c848(obj, 5);
        func_0200c848(obj, 4);
    }
    arg0->flags_c |= 1;
}
