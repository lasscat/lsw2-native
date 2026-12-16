/* Converted from lsw2-cpp (func_0204b29c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL (slot byte offset 0x24). */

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

static inline void vec_set(Vec3 *dst, const Vec3 *src) {
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

void func_0204b29c(ds_ptr arg0)
{
    ds_ptr obj;
    ds_ptr owner;
    u8 g2a;
    volatile s16 vb;
    volatile s16 va;

    obj = DS_FIELD_R(ds_ptr, arg0, 0x4);

    DS_FIELD_R(u32, obj, 0x8) &= ~(u32)0x800000u;
    DS_FIELD_R(u32, obj, 0x8) &= ~(u32)0x2000000u;
    vb = 0;
    va = 0;
    (void) vb;
    (void) va;

    if (DS_FIELD_R(u16, obj, 0xC8) != 0) {
        DS_FIELD_W(u16, obj, 0xC8, 0);
        DS_FIELD_W(u8, obj, 0xD0, 1);
    }

    /* vec_differs(obj.vec@0xB0, msg.pos@0x40) then vec_set / flag 0xD1. */
    if (vec_differs(DS_PTR(Vec3, obj + (u32)0xB0u),
                    DS_PTR(Vec3, arg0 + (u32)0x40u))) {
        vec_set(DS_PTR(Vec3, obj + (u32)0xB0u),
                DS_PTR(Vec3, arg0 + (u32)0x40u));
        DS_FIELD_W(u8, obj, 0xD1, 1);
    }

    /* ldr ip,[obj,#0]; ldr ip,[ip,#0x24]; blx ip : r0=obj,r1=0,r2=1,r3=1,[sp]=0 */
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 1, 1, 0);

    g2a = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A);
    if (DS_FIELD_R(u8, obj, 0x5DA) == g2a) {
        if (DS_FIELD_R(u32, DS_ADDR(data_027e02a8), 0x0) & 0x40u) {
            ds_ptr mark = ds_stack_mark();
            ds_ptr buf = ds_stack_alloc(28u);
            DS_FIELD_W(u8, buf, 0x0, g2a);
            func_020b04f0(DS_ADDR(data_0210794c), 0x45, buf, 0xFF);
            ds_stack_restore(mark);
        } else {
            ds_ptr rv = game_camera_get();
            func_020a99bc(rv, DS_FIELD_R(u8, arg0, 0x4C));
        }
    }

    owner = DS_FIELD_R(ds_ptr, arg0, 0x10);
    if (owner != 0) {
        DS_FIELD_W(u8, owner, 0x1AD, 0);
    }
    DS_FIELD_R(u32, obj, 0x8) &= ~(u32)0x2000u;
    DS_FIELD_W(u8, obj, 0x6BA, 0);
    DS_FIELD_W(u32, owner, 0x120, 0);
    func_020c3c34(owner + (u32)0xF4u, 0, 0, 6, 2);

    {
        u8 f = DS_FIELD_R(u8, obj, 0x6C4);
        if ((f & 0x4u) || ((f & 0x1u) == 0 && (f & 0x2u) == 0)) {
            func_0200c848((s32)obj, 5);
            func_0200c848((s32)obj, 4);
        }
    }

    DS_FIELD_R(u8, arg0, 0xC) |= 1u;
}
