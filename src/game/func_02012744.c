/* Converted from lsw2-cpp (func_02012744) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    s16 x, y, z;
    s16 pad;} Vec3s;

typedef struct {
    u32 unk0;
} UnkObj;

typedef struct {
    u16 flag_a : 1;
    u16 flag_b : 1;
    u16 flag_c : 1;
    u16 flag_d : 1;
} UnkFlags;

typedef struct {
    u16 v;
    u8 pad[14];
} ColU16;

typedef struct {
    u8 v;
    u8 pad[15];
} ColU8;

typedef struct {
    u32 v;
    u8 pad[12];
} ColU32;

typedef struct Link {
    ds_ptr head;
    ds_ptr next;
} Link;

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    s32 r;
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void move_to(ds_ptr o, ds_ptr self) {
    const Vec3 *src = DS_PTR(const Vec3, self + 0xb0u);
    Vec3 *dst = DS_PTR(Vec3, o + 0xb0u);
    if (vec_ne(dst, src)) {
        vec_set(dst, src);
        DS_FIELD_W(u8, o, 0xd1, 1);
    }
}

static inline ds_ptr outer(ds_ptr p) {
    return (p != 0u) ? (p - 4u) : 0u;
}

static inline void link_set(ds_ptr l_va, ds_ptr owner_va) {
    Link *l = DS_PTR(Link, l_va);
    ds_ptr cur;
    ds_ptr new_head = 0u;
    ds_ptr p = l->head;

    if (owner_va != 0u) {
        new_head = owner_va + 4u;
    }
    if (p != 0u) {
        cur = *DS_PTR(ds_ptr, p);
        if (cur != l_va) {
            do {
                p   = cur + 4u;
                cur = DS_PTR(Link, cur)->next;
            } while (cur != l_va);
        }
        *DS_PTR(ds_ptr, p) = l->next;
    }
    if (new_head != 0u) {
        l->head = new_head;
        l->next = *DS_PTR(ds_ptr, new_head);
        *DS_PTR(ds_ptr, new_head) = l_va;
    } else {
        l->head = 0u;
        l->next = 0u;
    }
}

static inline void clear_1d0(ds_ptr self) {
    DS_FIELD_W(u32, self, 0x194, 0);
    if (outer(DS_FIELD_R(ds_ptr, self, 0x1d0)) != 0u) {
        DS_FIELD_W(u8, outer(DS_FIELD_R(ds_ptr, self, 0x1d0)), 0x6ba, 0);
    }
}

static inline s32 flag_b(ds_ptr self) {
    return DS_FIELD_R(const UnkFlags, self, 0x14e).flag_b;
}

static inline void vec_normalize(const Vec3 *src, Vec3 *dst) {
    s64 t;
    s32 sq;
    s64 div;
    t = (s64)src->x * src->x + (s64)src->y * src->y + (s64)src->z * src->z;
    div = ds_hw_div64(1LL << 56, t);
    sq = (s32)ds_hw_sqrt64((u64)t << 2);
    div *= sq;
    dst->x = (s32)((div * src->x + (1LL << 44)) >> 45);
    dst->y = (s32)((div * src->y + (1LL << 44)) >> 45);
    dst->z = (s32)((div * src->z + (1LL << 44)) >> 45);
}

static inline void get_val(UnkVal *r, ds_ptr p) {
    if (p != 0u) {
        r->v = *DS_PTR(const s32, p);
    } else {
        r->v = 0;
    }
}

static inline s32 fx_mulv(s32 a, UnkVal b) {
    return (s32) (((s64) a * b.v + 0x800) >> 12);
}

static inline void vec_scale_x(Vec3 *v, const UnkVal *s) {
    v->x = fx_mulv(v->x, *s);
}

static inline void vec_scale_xy(Vec3 *v, const UnkVal *s) {
    vec_scale_x(v, s);
    v->y = fx_mulv(v->y, *s);
}

static inline void vec_scale(Vec3 *v, const UnkVal *s) {
    vec_scale_xy(v, s);
    v->z = fx_mulv(v->z, *s);
}

static inline s32 fx_divv(s32 a, UnkVal b) {
    return FX_Div(a, b.v);
}

static inline void vec_div_x(Vec3 *v, const UnkVal *s) {
    v->x = fx_divv(v->x, *s);
}

static inline void vec_div_xy(Vec3 *v, const UnkVal *s) {
    vec_div_x(v, s);
    v->y = fx_divv(v->y, *s);
}

static inline void vec_div(Vec3 *v, const UnkVal *s) {
    vec_div_xy(v, s);
    v->z = fx_divv(v->z, *s);
}

static inline void vec_add2(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void vec_add(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s64 z = a->z; // FAKE: wide position temporary reproduces the target register allocation.
    z     = (s32) z + b->z; // FAKE: narrow the addition to avoid setting carry flags.
    s32 y = a->y + b->y;
    s32 x = a->x + b->x;
    d->x  = x;
    d->y  = y;
    d->z  = (s32) z;
}

static inline void vec_sub_div(Vec3 *d, const Vec3 *a, const Vec3 *b, UnkVal *s, s32 frames) {
    d->z = a->z - b->z;
    d->y = a->y - b->y;
    d->x = a->x - b->x;
    s->v = frames << 12;
    vec_div(d, s);
}

static inline void vec_step(Vec3 *next, const Vec3 *pos, const Vec3 *target, UnkVal *time, s32 frames) {
    Vec3 vel;
    vec_sub_div(&vel, target, pos, time, frames);
    vec_add(next, pos, &vel);
}

void func_02012744(ds_ptr self, s32 arg1, ...) {
    const ColU8 *tab_ae = DS_PTR(const ColU8, DS_ADDR(data_020f03ae));
    const ColU8 *tab_af = DS_PTR(const ColU8, DS_ADDR(data_020f03af));
    const ColU16 *tab_b0 = DS_PTR(const ColU16, DS_ADDR(data_020f03b0));
    const ColU32 *tab_b4 = DS_PTR(const ColU32, DS_ADDR(data_020f03b4));
    ds_ptr mark = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc(0x48u);
    ds_ptr rot_va = ds_stack_alloc((u32)sizeof(Vec3s));
    ds_ptr scale_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr near_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr far_va = ds_stack_alloc((u32)sizeof(Vec3));
    u16 kind;
    ds_ptr o;
    Vec3 dir;
    Vec3 next;
    UnkVal dist;
    UnkVal cur;
    UnkVal time = {0};

    if (DS_FIELD_R(u16, self, 0x210) & 1) {
        switch (DS_FIELD_R(u8, self, 0x214)) {
            case 0:
                kind = DS_FIELD_R(u16, self, 0x212);
                if (kind == 0x133) {
                    s16 t                         = DS_FIELD_R(s16, self, 0x1be);
                    DS_FIELD_W(s16, self, 0x1be, t - 1);
                    if (t < 0) {
                        DS_FIELD_W(s16, self, 0x1be, 5);
                        DS_FIELD_W(s8, self, 0x1c1, DS_FIELD_R(s8, self, 0x1c1) + 1);
                        if (DS_FIELD_R(s8, self, 0x1c1) > tab_ae[DS_FIELD_R(u16, self, 0x212)].v) {
                            DS_FIELD_W(s8, self, 0x1c1, tab_ae[DS_FIELD_R(u16, self, 0x212)].v);
                        }
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, tab_ae[DS_FIELD_R(u16, self, 0x212)].v - DS_FIELD_R(s8, self, 0x1c1) + 0x8a, 0,
                                     1, 0);
                    }
                } else if (kind == 0xf3) {
                    if (DS_FIELD_R(s8, self, 0x1c1) == -1) {
                        DS_FIELD_W(u8, self, 0x214, 0x19);
                    } else {
                        s16 t                         = DS_FIELD_R(s16, self, 0x1be);
                        DS_FIELD_W(s16, self, 0x1be, t - 1);
                        if (t <= 0) {
                            DS_FIELD_W(s16, self, 0x1be, 600);
                            DS_FIELD_W(s8, self, 0x1c1, tab_ae[DS_FIELD_R(u16, self, 0x212)].v);
                            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 1, 1, 0);
                            DS_FIELD_W(u8, self, 0x1c0, 0);
                        }
                    }
                } else if (kind == 0xf5) {
                    if (DS_FIELD_R(s8, self, 0x1c1) == -1) {
                        DS_FIELD_W(u8, self, 0x214, 0x19);
                    }
                } else if (kind >= 0x18c && kind <= 0x195) {
                    DS_FIELD_R(u32, self, 8) |= 2;
                } else if (kind == 0x1b3) {
                    if (flag_b(self) == 1) {
                        DS_FIELD_R(u32, self, 8) |= 2;
                        func_02016664(self);
                    }
                }
                break;
            case 1:
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, DS_FIELD_R(u8, self, 0x215), 0, 1, 0);
                DS_FIELD_W(u8, self, 0x214, 2);
                break;
            case 2:
                if (flag_b(self) == 1) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 1, 1, 0);
                    DS_FIELD_W(u8, self, 0x214, 0);
                }
                break;
            case 5:
                if (DS_FIELD_R(u16, self, 0x212) == 0x165) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8c, 0, 1, 0);
                    clear_1d0(self);
                    DS_FIELD_W(u8, self, 0x214, 6);
                    func_0201f58c(self, 1);
                    ds_stack_restore(mark);
                    return;
                }
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x44, 0, 1, 0);
                DS_FIELD_PTR(UnkFlags, self, 0x14e)->flag_d = 0;
                DS_FIELD_W(u8, self, 0x214, 6);
                break;
            case 6:
                kind = DS_FIELD_R(u16, self, 0x212);
                if (kind == 0x165) {
                    DS_FIELD_W(u8, self, 0x214, 0);
                    DS_FIELD_W(u8, self, 0x1ad, 0);
                    DS_FIELD_W(u32, self, 0x194, tab_b4[DS_FIELD_R(u16, self, 0x212)].v);
                    ds_stack_restore(mark);
                    return;
                }
                if (flag_b(self) != 1) {
                    break;
                }
                if (kind == 0x161) {
                    clear_1d0(self);
                    DS_FIELD_W(u8, self, 0x214, 7);
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x45, 0, 1, 0);
                    func_02091dc4(DS_ADDR(data_0210930c), DS_FIELD_R(u8, self, 0x1db), 1);
                    DS_FIELD_W(u8, self, 0x1ad, 0);
                    break;
                }
                func_02016248(self);
                kind = DS_FIELD_R(u16, self, 0x212);
                if (kind == 0x6e || kind == 0x74 || kind == 0x75) {
                    func_02017310(self);
                }
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x45, 1, 1, 0);
                kind = DS_FIELD_R(u16, self, 0x212);
                if (kind == 0x45) {
                    DS_FIELD_PTR(UnkFlags, self, 0x14e)->flag_c = 0;
                } else if (kind == 0x13 || kind == 0x173) {
                    func_020140f8(self);
                }
                if (DS_FIELD_R(u16, self, 0x212) == 0x172) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8b, 1, 1, 0);
                }
                clear_1d0(self);
                if (DS_FIELD_R(u16, self, 0x212) == 0x184) {
                    DS_FIELD_W(u16, self, 0x1be, 0x96);
                    DS_FIELD_W(u8, self, 0x214, 9);
                    break;
                }
                DS_FIELD_W(u8, self, 0x214, 7);
                func_02091dc4(DS_ADDR(data_0210930c), DS_FIELD_R(u8, self, 0x1db), 1);
                func_02016664(self);
                break;
            case 9: {
                s16 t                         = DS_FIELD_R(s16, self, 0x1be);
                DS_FIELD_W(s16, self, 0x1be, t - 1);
                if (t <= 0) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x33, 0, 1, 0);
                    DS_FIELD_W(u8, self, 0x214, 0xa);
                }
                break;
            }
            case 0xa:
                if (flag_b(self) == 1) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 1, 1, 0);
                    DS_FIELD_W(u32, self, 0x194, 0x600);
                    DS_FIELD_W(u8, self, 0x1ad, 0);
                    DS_FIELD_W(u8, self, 0x214, 8);
                }
                break;
            case 0xd:
                if (flag_b(self) == 1) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x56, 0, 1, 0);
                    DS_FIELD_W(u8, self, 0x214, 0xe);
                }
                break;
            case 0xe:
                if (flag_b(self) == 1) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x58, 0, 1, 0);
                    DS_FIELD_W(u8, self, 0x214, 0xf);
                }
                break;
            case 0x11:
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x50, 1, 1, 0);
                DS_FIELD_W(u8, self, 0x214, 3);
                break;
            case 0x12:
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x51, 0, 1, 0);
                DS_FIELD_W(u8, self, 0x214, 0x13);
                break;
            case 0x13: {
                UnkVal *pc;
                ds_ptr p148;
                s32 n;
                get_val(&cur, DS_FIELD_R(ds_ptr, self, 0x148));
                pc   = &cur;
                p148 = DS_FIELD_R(ds_ptr, self, 0x148);
                n    = (p148 != 0u) ? (s32)((u32)DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, p148, 8), 4) << 12) : 0;
                if (pc->v >> 12 == (n >> 12) - 12) {
                    clear_1d0(self);
                    func_02016248(self);
                    func_02016664(self);
                }
                if (flag_b(self) != 1) {
                    break;
                }
                if (DS_FIELD_R(u16, self, 0x212) == 0x181) {
                    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xa6, 0x24);
                    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xa8, 0x5e);
                    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xaa, 0xa3);
                    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xac, 0xb1);
                    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xae, 0xd4);
                    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xb0, 0x28);
                    o = func_0205e80c(0x6f8u, 0u, 4);
                    if (o != 0u) {
                        s32 facing;
                        Vec3s *rot = DS_PTR(Vec3s, rot_va);
                        Vec3 *sc = DS_PTR(Vec3, scale_va);
                        rot->x = 0;
                        rot->y = (s16)DS_FIELD_R(u16, self, 0xca);
                        rot->z = 0;
                        sc->x  = 0x1000;
                        sc->y  = 0x1000;
                        sc->z  = 0x1000;
                        func_020accac(out_va, self + 0xb0u, rot_va, scale_va);
                        facing = 1;
                        if (DS_FIELD_R(u32, self, 8) & 0x80000000u) {
                            facing = 0;
                        }
                        o = func_020029c4(o, 2, 0x48u, facing, out_va);
                    }
                    func_0202c498(o + 0x5e0u, 0xb);
                    DS_VCALL(o, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), o, 0x70, 1, 1, 0);
                    func_02003998(o, 10);
                    DS_FIELD_R(u32, self, 8) &= ~1u;
                }
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x52, 0, 1, 0);
                func_02091dc4(DS_ADDR(data_0210930c), DS_FIELD_R(u8, self, 0x1db), 1);
                DS_FIELD_W(u8, self, 0x214, 0x14);
                kind                         = DS_FIELD_R(u16, self, 0x212);
                if (kind == 0x4b) {
                    DS_FIELD_W(u32, self, 0x194, 0x20);
                    DS_FIELD_W(u8, self, 0x1ad, 0);
                    DS_FIELD_W(u8, self, 0x1ac, 7);
                    DS_FIELD_W(u8, self, 0x214, 0);
                } else if (kind == 0x54) {
                    DS_FIELD_W(u32, self, 0x194, 0x100000);
                    DS_FIELD_W(u8, self, 0x1ad, 0);
                    DS_FIELD_R(u16, self, 0x210) &= ~1u;
                    DS_VCALL(self, 0x40u, void (*)(ds_ptr), self);
                } else if (kind == 0x110) {
                    Vec3s *rot = DS_PTR(Vec3s, rot_va);
                    Vec3 *sc = DS_PTR(Vec3, scale_va);
                    DS_FIELD_R(u32, self, 8) |= 2u;
                    sc->x  = 0x1000;
                    sc->y  = 0x1000;
                    sc->z  = 0x1000;
                    rot->x = 0;
                    rot->y = (s16)DS_FIELD_R(u16, self, 0xca);
                    rot->z = 0;
                    func_020accac(out_va, self + 0xb0u, rot_va, scale_va);
                    o = func_02015138(0x131u, 0u, out_va);
                    move_to(o, self);
                    DS_FIELD_W(u8, o, 0x89, DS_FIELD_R(u8, self, 0x89));
                    DS_FIELD_W(u8, o, 0x88, DS_FIELD_R(u8, self, 0x88));
                } else if (kind == 0x12a) {
                    Vec3s *rot = DS_PTR(Vec3s, rot_va);
                    Vec3 *sc = DS_PTR(Vec3, scale_va);
                    DS_FIELD_R(u32, self, 8) |= 2u;
                    sc->x  = 0x1000;
                    sc->y  = 0x1000;
                    sc->z  = 0x1000;
                    rot->x = 0;
                    rot->y = (s16)DS_FIELD_R(u16, self, 0xca);
                    rot->z = 0;
                    func_020accac(out_va, self + 0xb0u, rot_va, scale_va);
                    o = func_02015138(0x130u, 0u, out_va);
                    move_to(o, self);
                    DS_FIELD_W(u8, o, 0x89, DS_FIELD_R(u8, self, 0x89));
                    DS_FIELD_W(u8, o, 0x88, DS_FIELD_R(u8, self, 0x88));
                } else if (kind == 0x5e || kind == 0x17b || kind == 0x182) {
                    DS_VCALL(self, 0x40u, void (*)(ds_ptr), self);
                    DS_FIELD_W(u32, self, 0x194, 0);
                    DS_FIELD_W(u8, self, 0x1ad, 0);
                    DS_FIELD_R(u16, self, 0x210) &= ~1u;
                } else if (kind == 0x5c || kind == 0x67 || kind == 0xd5) {
                    Vec3s *rot = DS_PTR(Vec3s, rot_va);
                    Vec3 *sc = DS_PTR(Vec3, scale_va);
                    sc->x  = 0x1000;
                    sc->y  = 0x1000;
                    sc->z  = 0x1000;
                    rot->x = 0;
                    rot->y = (s16)DS_FIELD_R(u16, self, 0xca);
                    rot->z = 0;
                    func_020accac(out_va, self + 0xb0u, rot_va, scale_va);
                    o = func_02015138((u32)DS_FIELD_R(u16, self, 0x212) + 1u, 0u, out_va);
                    move_to(o, self);
                    link_set(o + 0x1c8u, self);
                    DS_FIELD_R(u32, self, 8) &= ~1u;
                    func_02001990(self, 0);
                    DS_FIELD_W(u8, self, 0x214, 0x14);
                } else if (kind == 0x41) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8b, 1, 1, 0);
                    DS_FIELD_W(u32, self, 0x194, 0);
                    DS_FIELD_W(u8, self, 0x1ad, 0);
                } else if (kind == 0x98 || kind == 0x5b) {
                    DS_FIELD_W(u8, self, 0x1c1, 1);
                    DS_FIELD_W(ds_ptr, self, 0x14, DS_ADDR(func_020160f4));
                    DS_FIELD_W(u32, self, 0x84, 0x10);
                } else if (kind == 0x6f) {
                    func_02017310(self);
                    DS_FIELD_R(u32, self, 8) |= 0x1000000u;
                } else if (kind == 0x161) {
                    u8 b;
                    u16 h;
                    func_0202532c(self);
                    DS_FIELD_W(u32, self, 0x194, 0x600);
                    DS_FIELD_W(u8, self, 0x1ad, 0);
                    b                             = tab_af[DS_FIELD_R(u16, self, 0x212)].v;
                    if (b != 0) {
                        DS_FIELD_W(u8, self, 0x1ac, b);
                    }
                    h = tab_b0[DS_FIELD_R(u16, self, 0x212)].v;
                    if (h != 0) {
                        DS_FIELD_W(u16, self, 0x1aa, h);
                    }
                    DS_FIELD_W(u8, self, 0x214, 8);
                }
                break;
            }
            case 0x14:
                if (DS_FIELD_R(u16, self, 0x212) == 0x14f) {
                    o = func_02017800(self, 0);
                    if (o != 0 && (DS_FIELD_R(u32, o, 8) & 0x800)) {
                        DS_FIELD_W(u32, self, 0x194, 0x800);
                        DS_FIELD_W(u8, self, 0x1ad, 0);
                        DS_FIELD_W(u8, self, 0x214, 0);
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 0, 1, 0);
                    }
                }
                break;
            case 0xb:
                DS_FIELD_PTR(UnkFlags, self, 0x14e)->flag_d = 1;
                DS_FIELD_W(u8, self, 0x214, 0xc);
                break;
            case 0xc:
                if (DS_FIELD_PTR(UnkFlags, self, 0x14e)->flag_b == 1) {
                    DS_FIELD_PTR(UnkFlags, self, 0x14e)->flag_d = 0;
                    kind                                         = DS_FIELD_R(u16, self, 0x212);
                    if (kind == 0x6e || kind == 0x74 || kind == 0x75) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x35, 1, 1, 0);
                        DS_FIELD_W(u8, self, 0x214, 8);
                    } else if (kind == 0x161) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x52, 0, 1, 0);
                        DS_FIELD_W(u8, self, 0x214, 8);
                    } else {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 1, 1, 0);
                        DS_FIELD_W(u8, self, 0x214, 0);
                    }
                }
                break;
            case 0x17:
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 1, 1, 0);
                DS_FIELD_W(u8, self, 0x214, 0);
                break;
            case 0x19:
                kind = DS_FIELD_R(u16, self, 0x212);
                if (kind == 0x5d || kind == 0x68 || kind == 0xd6) {
                    Vec3s *rot = DS_PTR(Vec3s, rot_va);
                    Vec3 *sc = DS_PTR(Vec3, scale_va);
                    DS_FIELD_R(u32, self, 8) |= 2u;
                    if (outer(DS_FIELD_R(ds_ptr, self, 0x1c8)) != 0u) {
                        DS_FIELD_R(u32, outer(DS_FIELD_R(ds_ptr, self, 0x1c8)), 8) |= 2u;
                    }
                    sc->x  = 0x1000;
                    sc->y  = 0x1000;
                    sc->z  = 0x1000;
                    rot->x = 0;
                    rot->y = (s16)DS_FIELD_R(u16, self, 0xca);
                    rot->z = 0;
                    func_020accac(out_va, self + 0xb0u, rot_va, scale_va);
                    o = func_02015138((u32)DS_FIELD_R(u16, self, 0x212) - 1u, 0u, out_va);
                    move_to(o, self);
                    if (outer(DS_FIELD_R(ds_ptr, self, 0x1c8)) != 0u) {
                        DS_FIELD_W(u8, o, 0x89, DS_FIELD_R(u8, outer(DS_FIELD_R(ds_ptr, self, 0x1c8)), 0x89));
                        DS_FIELD_W(u8, o, 0x88, DS_FIELD_R(u8, outer(DS_FIELD_R(ds_ptr, self, 0x1c8)), 0x88));
                    }
                    break;
                }
                if (kind == 0x142) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x33, 0, 1, 0);
                    DS_FIELD_W(u8, self, 0x214, 0x1c);
                    DS_FIELD_R(u32, self, 8) |= 0x800;
                    func_020140f8(self);
                    func_02016664(self);
                    break;
                }
                if (kind == 0xee) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8b, 0, 1, 0);
                    func_020140f8(self);
                    func_02016664(self);
                    DS_FIELD_R(u32, self, 8) |= 0x800;
                    DS_FIELD_W(u8, self, 0x214, 0x1a);
                    break;
                }
                if (kind >= 0x103 && kind <= 0x105) {
                    func_0201755c(self);
                } else {
                    func_02016248(self);
                }
                if (DS_FIELD_R(u16, self, 0x212) == 0x5b) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 1, 1, 0);
                    DS_FIELD_W(u8, self, 0x214, 0);
                    DS_FIELD_W(ds_ptr, self, 0x14, 0);
                    DS_FIELD_W(u32, self, 0x84, 4);
                    DS_FIELD_W(u32, self, 0x194, 0x800);
                    DS_FIELD_W(u8, self, 0x1c1, 1);
                    DS_FIELD_W(u8, self, 0x1c0, 0);
                    DS_FIELD_W(u8, self, 0x1ad, 0);
                    break;
                }
                func_020140f8(self);
                func_02016664(self);
                kind = DS_FIELD_R(u16, self, 0x212);
                if (kind == 0x17 || kind == 0x108 || kind == 0x178 || kind == 0xb9 || kind == 0x155 || kind == 0x156 ||
                    kind == 0xe9 || kind == 0xf3 || kind == 0xf5) {
                    if (kind == 0xb9 || kind == 0x178 || kind == 0x155 || kind == 0x156) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8b, 0, 1, 0);
                        DS_FIELD_W(u32, self, 0x84, 4);
                    } else if (kind == 0xf3 || kind == 0xf5) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x78, 0, 1, 0);
                    }
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x33, 0, 1, 0);
                    DS_FIELD_W(u8, self, 0x214, 0x1a);
                    DS_FIELD_R(u32, self, 8) |= 0x800;
                } else if (kind == 0x6e || kind == 0xe0 || kind == 0xe1 || kind == 0x74 || kind == 0x75 || kind == 0xa4 ||
                           kind == 0x96 || kind == 0x9c) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x33, 0, 1, 0);
                    DS_FIELD_W(u8, self, 0x214, 0x1a);
                    DS_FIELD_W(u32, self, 0x84, 4);
                    DS_FIELD_R(u32, self, 8) |= 0x800;
                } else {
                    DS_FIELD_R(u32, self, 8) |= 2;
                }
                break;
            case 0x1a:
                if (flag_b(self) == 1) {
                    kind = DS_FIELD_R(u16, self, 0x212);
                    if (kind == 0xee) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 1, 1, 0);
                        DS_FIELD_W(u8, self, 0x214, 0);
                        DS_FIELD_W(u8, self, 0x1c1, 1);
                        DS_FIELD_W(u8, self, 0x1c0, 0);
                        DS_FIELD_W(u8, self, 0x1ad, 0);
                        DS_FIELD_R(u32, self, 8) &= ~0x800;
                        break;
                    }
                    if (kind == 0xf3 || kind == 0xf5) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x7a, 0, 1, 0);
                    }
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x35, 0, 1, 0);
                    DS_FIELD_W(u8, self, 0x214, 0x1b);
                    if (DS_FIELD_R(u16, self, 0x212) == 0xb9 || DS_FIELD_R(u16, self, 0x212) == 0x178) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8c, 0, 1, 0);
                    }
                    kind = DS_FIELD_R(u16, self, 0x212);
                    if (kind == 0x155 || kind == 0x156) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8c, 1, 1, 0);
                    }
                    kind = DS_FIELD_R(u16, self, 0x212);
                    if (kind == 0xa4) {
                        func_02001990(self, 1);
                    } else if (kind == 0x9c) {
                        DS_FIELD_R(u32, self, 8) |= 2;
                    } else if (kind == 0x6e || kind == 0x74 || kind == 0x75) {
                        DS_FIELD_W(u32, self, 0x194, 0x600);
                        DS_FIELD_W(u8, self, 0x214, 8);
                        DS_FIELD_R(u32, self, 8) &= ~0x800;
                        func_02001990(self, 1);
                    } else if (kind == 0xe0 || kind == 0xe1) {
                        DS_FIELD_W(u32, self, 0x194, 0x800);
                        DS_FIELD_W(u8, self, 0x214, 0x10);
                        DS_FIELD_R(u32, self, 8) &= ~0x800;
                        func_02001990(self, 1);
                    }
                } else if (DS_FIELD_R(u16, self, 0x212) == 0xee) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 1, 1, 0);
                    DS_FIELD_W(u8, self, 0x214, 0);
                    DS_FIELD_W(u8, self, 0x1c1, 1);
                    DS_FIELD_W(u8, self, 0x1c0, 0);
                    DS_FIELD_W(u8, self, 0x1ad, 0);
                    DS_FIELD_R(u32, self, 8) &= ~0x800;
                }
                break;
            case 0x1c:
                o = func_02017800(self, 0);
                if (flag_b(o) == 1) {
                    DS_VCALL(o, 0x54u, void (*)(ds_ptr), o);
                    DS_FIELD_W(u8, self, 0x1c1, 1);
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 0, 1, 0);
                    DS_FIELD_W(u8, self, 0x214, 0);
                    DS_FIELD_R(u32, self, 8) &= ~0x800;
                    DS_FIELD_W(u8, self, 0x1c0, 0);
                }
                break;
        }
    } else if (DS_FIELD_R(u16, self, 0x210) & 2) {
        Vec3 *near_pt = DS_PTR(Vec3, near_va);
        Vec3 *far_pt = DS_PTR(Vec3, far_va);
        ds_ptr cam;
        s64 d;
        s32 dx, dy, dz;

        near_pt->x = 0;
        near_pt->y = 0;
        near_pt->z = 0;
        far_pt->x  = 0;
        far_pt->y  = 0;
        far_pt->z  = 0;
        NNS_G3dScrPosToWorldLine(0x18, 0x114, near_va, far_va);
        dir.x = far_pt->x - near_pt->x;
        dir.y = far_pt->y - near_pt->y;
        dir.z = far_pt->z - near_pt->z;
        if (dir.x == 0 && dir.y == 0 && dir.z == 0) {
            vec_set(&dir, DS_PTR(const Vec3, DS_ADDR(data_020ff9b4)));
        } else {
            vec_normalize(&dir, &dir);
        }
        cam = game_camera_get();
        dy  = DS_FIELD_R(s32, self, 0xb4) - DS_FIELD_R(s32, cam, 0x2c);
        dx  = DS_FIELD_R(s32, self, 0xb0) - DS_FIELD_R(s32, cam, 0x28);
        dz  = DS_FIELD_R(s32, self, 0xb8) - DS_FIELD_R(s32, cam, 0x30);
        d   = (s64)dx * dx + (s64)dy * dy + (s64)dz * dz;
        dist.v = ((s32)ds_hw_sqrt64((u64)d << 2) + 1) >> 1;
        vec_scale(&dir, &dist);
        vec_add2(&dir, &dir, near_pt);
        vec_step(&next, DS_PTR(const Vec3, self + 0xb0u), &dir, &time, DS_FIELD_R(s16, self, 0x1be));
        if (vec_ne(DS_PTR(const Vec3, self + 0xb0u), &next)) {
            vec_set(DS_PTR(Vec3, self + 0xb0u), &next);
            DS_FIELD_W(u8, self, 0xd1, 1);
        }
        DS_FIELD_R(s16, self, 0x1be)--;
        if (DS_FIELD_R(s16, self, 0x1be) == 0) {
            func_0208c638((s32)DS_ADDR(data_02104dc4),
                          (s32)DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x47a),
                          (s32)DS_FIELD_R(u8, self, 0x1de));
            DS_FIELD_R(u16, self, 0x210) &= ~2u;
            DS_FIELD_R(u32, self, 8) |= 2u;
            game_state_queue_slot_message((s32)DS_ADDR(data_02102900), 1, 0x16, 0);
        }
    }
    if (DS_FIELD_R(u8, self, 0x1b2) == 1 && !(DS_FIELD_R(u16, self, 0x1a8) & 0x20)) {
        DS_FIELD_R(u32, self, 8) |= 2u;
    }
    ds_stack_restore(mark);
    func_02010384(self, arg1);
}
