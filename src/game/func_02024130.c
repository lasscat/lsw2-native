/* Converted from lsw2-cpp (func_02024130) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL */
typedef struct {
    s32 v;} UnkVal;
typedef struct {
    u16 a : 1;
    u16 b : 1;} Flags;
typedef struct {
    s32 v;} Fx;
typedef struct {
    Fx x, y, z;} Vec3;
typedef struct {
    s32 id;
    s8 index;
    s16 angle;
    u8 pad[20];} Record;
static inline s16 angle2(Fx x, Fx z) {
    return func_020985d8(x.v, z.v);
}
static inline s16 angle(const Vec3 *v) {
    Fx z = v->z;
    return angle2(v->x, z);
}
/* *out = a - b (component-wise), then return the XZ angle of the difference. */
static inline s16 diff_angle(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    Fx z, y, x;
    z.v    = a->z.v - b->z.v;
    y.v    = a->y.v - b->y.v;
    x.v    = a->x.v - b->x.v;
    out->x = x;
    out->y = y;
    out->z = z;
    return angle(out);
}

/*
 * Four-step state machine on the u8 at 0x1bc, then forwards to func_02012744.
 * 0: when 0x21c != 0x220 and 0x21c == 5, run vcall action(0x56), set byte 0x5d6
 *    of the linked object (0x218) and point its 0x6ac back at self, call
 *    func_02004b78(linked, 0x2c), go to 1; always copy 0x220 into 0x21c.
 *    When equal, clear both.
 * 1-3: wait for bit 1 of the halfword at 0x14e, then action(0x57/0x58/0) and
 *    advance (1->2->3->0). Step 2 also calls func_02001990(linked, 1) and either
 *    attaches a new func_0205e80c/func_020363f4 object at linked+0x5e0 or, when
 *    bit 0x40 of DS_GLOBAL(s32, data_027e02a8) is set, sends record 0x11 (linked vcall 0x08 result,
 *    the XZ angle of self->0xb0 minus linked->0xb0, s8 at 0x225) to func_020b04f0.
 *    Step 3 clears byte 0x5d6 of the linked object.
 */
void func_02024130(ds_ptr self, s32 arg1, ...) {
    switch (DS_FIELD_R(u8, self, 0x1bc)) {
        case 0:
            if (DS_FIELD_R(s32, self, 0x21c) != DS_FIELD_R(s32, self, 0x220)) {
                if (DS_FIELD_R(s32, self, 0x21c) == 5) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x56, 0, 1, 0);
                    DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, self, 0x218), 0x5d6, 1);
                    DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, self, 0x218), 0x6ac, self);
                    func_02004b78(DS_FIELD_R(ds_ptr, self, 0x218), 0x2c);
                    DS_FIELD_W(u8, self, 0x1bc, 1);
                }
                DS_FIELD_W(s32, self, 0x21c, DS_FIELD_R(s32, self, 0x220));
            } else {
                DS_FIELD_W(s32, self, 0x220, 0);
                DS_FIELD_W(s32, self, 0x21c, 0);
            }
            break;
        case 1:
            if (DS_PTR(Flags, (u32)self + 0x14Eu)->b == 1) {
                DS_FIELD_W(u8, self, 0x1bc, 2);
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x57, 0, 1, 0);
            }
            break;
        case 2:
            if (DS_PTR(Flags, (u32)self + 0x14Eu)->b == 1) {
                ds_ptr linked = DS_FIELD_R(ds_ptr, self, 0x218);
                DS_FIELD_W(u8, self, 0x1bc, 3);
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x58, 0, 1, 0);
                func_02001990(linked, 1);
                if (!(DS_GLOBAL(s32, data_027e02a8) & 0x40)) {
                    ds_ptr p = func_0205e80c(0x10, 1, 4);
                    if (p) {
                        func_020363f4(p, linked, DS_FIELD_R(s8, self, 0x225));
                    }
                    func_0202c1a8((s32)(linked + 0x5e0u), (s32)p);
                } else {
                    ds_ptr mark = ds_stack_mark();
                    ds_ptr r_va = ds_stack_alloc(sizeof(Record));
                    Record *r = DS_PTR(Record, r_va);
                    Vec3 d;
                    r->id    = DS_VCALL(linked, 0x8u, s32 (*)(ds_ptr), linked);
                    r->angle = diff_angle(&d, DS_PTR(Vec3, (u32)self + 0xb0u),
                                              DS_PTR(Vec3, (u32)linked + 0xb0u));
                    r->index = DS_FIELD_R(s8, self, 0x225);
                    func_020b04f0(DS_ADDR(data_0210794c), 0x11, r_va, 0xff);
                    ds_stack_restore(mark);
                }
            }
            break;
        case 3:
            if (DS_PTR(Flags, (u32)self + 0x14Eu)->b == 1) {
                DS_FIELD_W(u8, self, 0x1bc, 0);
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 0, 1, 0);
                DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, self, 0x218), 0x5d6, 0);
            }
            break;
    }
    func_02012744(self, arg1);
}
