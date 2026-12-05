/* Converted from lsw2-cpp (func_02020f04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;} Vec3;

typedef struct Self {
    ds_ptr vptr;
    u8 pad4[0xb0 - 4];
    Vec3 pos; /* 0xb0 */
    u8 padbc[0xca - 0xbc];
    u16 angle; /* 0xca */
    u8 padcc[0x216 - 0xcc];
    u8 f216;
    u8 pad217;
    ds_ptr sub; /* 0x218 */
} Self;

enum {
    CHILD_SIZE = 0x3a0,
    FX_SEVEN   = 0x7000,
};

/* Runs the base initialiser func_02011384 (type 10), installs the vtable at
 * DS_GLOBAL(u32, data_020fd670) and clears +0x216. Allocates a 0x3a0-byte child
 * through operator new (func_0205e80c, heap 3, align 4) and its constructor
 * func_020bbfe8, binds it to ids 0x1150 and 0xf8c, then places it at
 * self->pos + (sin * 7.0, 7.0, cos * 7.0) with the angle index +0xca >> 4
 * (child +0x45 is set only when the position changes). Finishes with
 * func_020bc4cc(child, 1) and clears child +0x39c. */
ds_ptr func_02020f04(ds_ptr self_va, s32 a1, s32 a2) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    ds_ptr sub_va;
    ds_ptr table = DS_ADDR(data_020f88c4);
    s32 i, dx, dz, sn, cs;
    Vec3 v;

    func_02011384(self_va, 10u, (u32) a1, a2);
    self->vptr = DS_ADDR(data_020fd670);
    self->f216 = 0;

    sub_va = func_0205e80c(CHILD_SIZE, 3u, 4);
    if (sub_va != 0u) {
        sub_va = func_020bbfe8(sub_va);
    }
    self->sub = sub_va;
    func_020bbeb0(self->sub, func_0205ab44(0x1150u));
    func_020bbf78(self->sub, 0xf8c, (s32) func_0205ab58(0xf8cu), 0);

    i  = self->angle >> 4;
    sn = DS_FIELD_R(s16, table, (u32)(i * 2) * 2u);
    cs = DS_FIELD_R(s16, table, (u32)(i * 2 + 1) * 2u);
    {
        s64 t = sn;
        t = (t * FX_SEVEN + 0x800) >> 12;
        dx = (s32) t;
    }
    {
        s64 t = cs;
        t = (t * FX_SEVEN + 0x800) >> 12;
        dz = (s32) t;
    }
    v.x = self->pos.x + dx;
    v.y = self->pos.y + FX_SEVEN;
    v.z = self->pos.z + dz;

    /* Sub::SetPos inlined: compare the child's +0x24/+0x28/+0x2C words against
     * the new position and write all three plus the +0x45 dirty byte only when
     * they differ (ARM: cmp/ldreq chains then the three str and one strb). */
    if (DS_FIELD_R(s32, sub_va, 0x24u) != v.x ||
        DS_FIELD_R(s32, sub_va, 0x28u) != v.y ||
        DS_FIELD_R(s32, sub_va, 0x2Cu) != v.z) {
        DS_FIELD_W(s32, sub_va, 0x24u, v.x);
        DS_FIELD_W(s32, sub_va, 0x28u, v.y);
        DS_FIELD_W(s32, sub_va, 0x2Cu, v.z);
        DS_FIELD_W(u8, sub_va, 0x45u, 1u);
    }
    func_020bc4cc(sub_va, 1);
    DS_FIELD_W(u8, sub_va, 0x39cu, 0);
    return self_va;
}
