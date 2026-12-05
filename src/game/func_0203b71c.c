/* Converted from lsw2-cpp (func_0203b71c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct Flags14E {
    u16 b0 : 1;
    u16 b1 : 1;
    u16 rest : 14;
} Flags14E;

/* Partial interface: unknown virtuals keep their observed vtable slots. */
typedef struct Obj {
    ds_ptr vtable;
    u8 pad04[4];
    u32 flags8;
    u8 pad0C[0x60 - 0xC];
    Vec3 pos60;
    u8 pad6C[0x14E - 0x6C];
    Flags14E f14E;
    u8 pad150[0x1A8 - 0x150];
    u16 h1A8;
    u8 pad1AA[0x5E0 - 0x1AA];
    u8 sub5E0[4];
} Obj;

typedef struct Self {
    ds_ptr vtbl;
    ds_ptr obj;
    u8 pad08[0x14 - 0x8];
    s32 v14;
    s32 v18;
    u8 pad1C[0x20 - 0x1C];
    u8 b20;
    u8 pad21[0x30 - 0x21];
    s16 h30;
    u8 pad32[0x34 - 0x32];
    Vec3 v34;
    u8 pad40[0x4C - 0x40];
    s32 v4C;
    s32 state;
    s32 v54;
} Self;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/* Virtual method (reached only through the vtable at data_020fe18c) that
 * advances a six-step state machine kept in self->state (0x50). States 0, 3
 * and 5 call obj's slot-0x24 virtual with 0x68 and then go back to state 1;
 * state 1 waits for func_0203bc38, resets obj->pos60 from DS_GLOBAL(Vec3, data_020ff9b4) and
 * picks state 4 if a scaled 0..99 value from func_02062ae4 exceeds 50, else
 * state 2; states 2 and 4 call the slot with 0x6A
 * and move on to 3 or 5, which wait for bit 1 of obj's halfword at 0x14E. */
void func_0203b71c(ds_ptr self_va) {
    Self *self = DS_PTR(Self, self_va);
    Obj *obj = DS_PTR(Obj, self->obj);
    s32 r;

    switch (self->state) {
        case 0: {
            ds_ptr sp_mark = ds_stack_mark();
            ds_ptr tmp_va = ds_stack_alloc(12u);

            self->v54 = func_0202cb44(self->obj + 0x5E0u);
            r = self->v14;
            self->v18 = r;
            func_020906a8(tmp_va, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u), r, self->b20);
            vec_set(&self->v34, DS_PTR(Vec3, tmp_va));
            ds_stack_restore(sp_mark);
            DS_VCALL(self->obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->obj, 0x68, 1, 1, 0);
            self->v4C = 0x68;
            func_0203bca0(self_va);
            self->state = 1;
            self->h30 = 5;
            break;
        }
        case 1:
            if (func_0203bc38(self_va) == 0) {
                return;
            }
            vec_set(&obj->pos60, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
            if (func_02062ae4(99) > 50u) {
                self->state = 4;
            } else {
                self->state = 2;
            }
            break;
        case 2:
            self->v54 = func_0202cb44(self->obj + 0x5E0u);
            if (self->v54 != 0) {
                func_02018200(self->obj, (ds_ptr)self->v54, 0);
            }
            obj->h1A8 |= 2u;
            DS_VCALL(self->obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->obj, 0x6A, 0, 1, 0);
            self->state = 3;
            break;
        case 3:
            if (obj->f14E.b1 != 1u) {
                return;
            }
            r = func_0202cb44(self->obj + 0x5E0u);
            self->v54 = r;
            if (r != 0) {
                func_02005854(self->obj, 0xCu, 0, 5, r);
            }
            func_0203bad0(self_va);
            DS_VCALL(self->obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->obj, 0x68, 1, 1, 0);
            obj->flags8 &= ~0x200u;
            self->v4C = 0x68;
            func_0203bca0(self_va);
            self->state = 1;
            self->h30 = 5;
            break;
        case 4:
            obj->flags8 |= 0x200u;
            self->v54 = func_0202cb44(self->obj + 0x5E0u);
            if (self->v54 != 0) {
                func_02018200(self->obj, (ds_ptr)self->v54, 0);
            }
            obj->h1A8 |= 2u;
            DS_VCALL(self->obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->obj, 0x6A, 0, 1, 0);
            self->state = 5;
            break;
        case 5:
            if (obj->f14E.b1 != 1u) {
                return;
            }
            r = func_0202cb44(self->obj + 0x5E0u);
            self->v54 = r;
            if (r != 0) {
                func_02005854(self->obj, 0xAu, 0, 5, r);
            }
            func_0203bad0(self_va);
            DS_VCALL(self->obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->obj, 0x68, 1, 1, 0);
            obj->flags8 &= ~0x200u;
            self->v4C = 0x68;
            func_0203bca0(self_va);
            self->state = 1;
            self->h30 = 5;
            break;
    }
}
