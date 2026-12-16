/* Converted from lsw2-cpp (func_02080b28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u16 v;
} Half;

typedef struct {
    Half x;
    Half y;
    Half z;
} Rot3;

typedef struct {
    s32 v;
} UnkVal;

typedef struct {
    u16 x;
    u16 y;
} Point;

typedef struct {
    s16 f00;
    s16 f02;
} ShortPair;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
} Byte4;

typedef struct {
    u8 b[6];
} Color6;

typedef struct {
    u8 pad0[0x28];
    Vec3 pos;
    u8 pad1[0x40 - 0x34];
    Rot3 rot;
    u8 f46[2];
    u8 f48;
    u8 f49;
    u8 pad2[0x1ac - 0x4a];
    u32 f1ac;
    u8 f1b0;
} Cam;

typedef struct {
    u8 pad[0x2a];
    u8 f2a;
} Cfg;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad[0x29];
    u16 f2a;
    u16 f2c;
} Touch;

typedef struct {
    u8 pad[4];
    s32 f4;
    u8 pad8[0x28 - 8];
    u8 f28;
} State;

typedef struct {
    ds_ptr cur;
} StateMgr;

typedef struct {
    u8 pad[0x7a];
    u16 f7a;
    u8 pad7c[0xb2 - 0x7c];
    u16 fb2;
} Child;

typedef struct {
    u8 pad[0x18];
    ds_ptr child;
    u8 pad1c[0x27 - 0x1c];
    u8 f27;
} Slot;

/* Declaration-only interface: slot 0x04 releases the part, slot 0x24 is
 * called with (0x63, 0, 1, 0). Other slots are unknown placeholders. */
typedef struct Part {
    ds_ptr vtable;
    u8 pad4[4];
    u32 f8;
    u8 padc[0xb0 - 0xc];
    Vec3 pos;
    Vec3 scale;
    u8 padc8[0xd1 - 0xc8];
    u8 dirty;
    u8 padd2[0x14e - 0xd2];
    u16 f14e;
    u8 pad150[0x186 - 0x150];
    u16 f186;
    u8 pad188[0x1b8 - 0x188];
    Slot slots[10];
} Part;

typedef struct {
    ds_ptr f0;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fa;
    s16 fc;
    s16 fe;
    u8 x;
    u8 y;
    u8 w;
    u8 h;
    u8 timer;
} Button;

typedef struct {
    u8 pad[0x24];
    Vec3 pos;
    Vec3 scale;
    Rot3 rot;
    u8 padca[2];
    u8 fcc;
    u8 fcd;
    u8 padce[2];
} Record;

typedef struct {
    u8 pad0[0x28];
    ds_ptr front[8];
    u8 f48[0x60 - 0x48];
    u8 f60[8];
    u8 f68[8];
    u8 pad70[0xa4 - 0x70];
    Color6 color;
    u8 padaa[2];
    ds_ptr btn[5];
    ds_ptr back[8];
    ds_ptr model;
    u8 pade4[0xec - 0xe4];
    s32 fec[6];
    s16 tx;
    s16 ty;
    s32 sel;
    s32 tab[6];
    s32 f124;
    s32 selected;
    s32 f12c;
    u8 f130;
} Self;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void rot_swz(Rot3 *d, const Rot3 *s) {
    d->x = s->z;
    d->y = s->y;
    d->z = s->x;
}

static inline s32 half_eq(u16 a, Half b) {
    return a == b.v;
}

static inline s32 rot_eq(const Rot3 *a, const Rot3 *b) {
    return half_eq(a->x.v, b->x) && half_eq(a->y.v, b->y) && half_eq(a->z.v, b->z);
}

static inline void half_set(Half *d, Half s) {
    d->v = s.v;
}

static inline void rot_set(Rot3 *d, const Rot3 *s) {
    half_set(&d->x, s->x);
    half_set(&d->y, s->y);
    half_set(&d->z, s->z);
}

static inline void color_set(Color6 *d, const Color6 *s) {
    d->b[0] = s->b[0];
    d->b[1] = s->b[1];
    d->b[2] = s->b[2];
    d->b[3] = s->b[3];
    d->b[4] = s->b[4];
    d->b[5] = s->b[5];
}

static inline void part_set_pos(Part *p, const Vec3 *v) {
    if (vec_ne(&p->pos, v)) {
        vec_set(&p->pos, v);
        p->dirty = 1;
    }
}

static inline void part_set_scale(Part *p, const Vec3 *v) {
    if (vec_ne(&p->scale, v)) {
        vec_set(&p->scale, v);
        p->dirty = 1;
    }
}

static inline s32 pack_byte4(Byte4 b) {
    return (s32)((u32)b.f00 | ((u32)b.f01 << 8) | ((u32)b.f02 << 16) | ((u32)b.f03 << 24));
}

static inline s32 pack_point(Point pt) {
    return (s32)((u32)pt.x | ((u32)pt.y << 16));
}

void game_customizer_update(ds_ptr self_va) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    Color6 *colors = DS_PTR(Color6, DS_ADDR(data_02104de2));
    const u8 *slot_map = DS_PTR(const u8, DS_ADDR(data_020f020c));
    ds_ptr mark    = ds_stack_mark();
    ds_ptr hit_va  = ds_stack_alloc(4u);
    ds_ptr out_va  = ds_stack_alloc(8u);
    ds_ptr pair_va = ds_stack_alloc((u32)sizeof(ShortPair));
    ds_ptr rec_va  = ds_stack_alloc((u32)sizeof(Record));
    Vec3 v;
    Vec3 a;
    Vec3 sc;
    Point pt;
    UnkVal s;
    Rot3 r;
    Byte4 bytes2;
    Byte4 bytes;
    Rot3 q;
    Rot3 p;
    Vec3 *pv;
    Rot3 *pr;
    Cam *o;
    s32 mask;
    s32 i;
    ds_ptr m;
    s32 n;

    if (DS_GLOBAL(s32, data_027e02a4) == 0) {
        DS_GLOBAL(s32, data_027e02a4) = 1;
    } else {
        DS_GLOBAL(s32, data_027e02a4) = 0;
    }
    o       = DS_PTR(Cam, game_camera_get());
    o->f1b0 = 0;
    o->f1ac |= 4u;
    v.x = 0;
    v.y = 0x9000;
    v.z = 0x1e000;
    pv  = &v;
    o   = DS_PTR(Cam, game_camera_get());
    if (vec_ne(&o->pos, pv)) {
        vec_set(&o->pos, pv);
        o->f49 = 1;
    }
    q.x.v = 0;
    q.y.v = 0;
    q.z.v = 0xfddeu;
    p     = q;
    o     = DS_PTR(Cam, game_camera_get());
    pr    = &r;
    rot_swz(pr, &p);
    if (!rot_eq(pr, &o->rot)) {
        rot_set(&o->rot, pr);
        o->f48 = 1;
    }

    s.v = 0x1000;
    game_camera_update(game_camera_get(), s.v, DS_GLOBAL(Cfg, data_021027f8).f2a);
    if (DS_GLOBAL(s32, data_027e02a4) == 0) {
        DS_GLOBAL(s32, data_027e02a4) = 1;
    } else {
        DS_GLOBAL(s32, data_027e02a4) = 0;
    }

    if (DS_GLOBAL(Touch, data_021044a4).b4) {
        *DS_PTR(s32, hit_va) = 6;
        pt.x = DS_GLOBAL(Touch, data_021044a4).f2a;
        pt.y = DS_GLOBAL(Touch, data_021044a4).f2c;
        if (game_touch_hit_test_rects((s32)DS_ADDR(data_021044a4), pack_point(pt), DS_ADDR(data_020f01cc), 6, hit_va)) {
            func_02081d00(self_va, *DS_PTR(const s32, hit_va));
            game_audio_play_sfx(0xb4, 0);
        } else if (game_touch_hit_test_rects((s32)DS_ADDR(data_021044a4), pack_point(pt), DS_ADDR(data_020f019c), 6, hit_va)) {
            s32 idx = *DS_PTR(const s32, hit_va) + self->tab[self->sel] * 2;
            if (self->back[idx % 8] != 0u && self->front[idx % 8] == 0u) {
                game_audio_play_sfx(0x12, 0);
                self->selected = idx;
            } else {
                game_audio_play_sfx(0xb7, 0);
            }
        } else if (game_touch_hit_test_rects((s32)DS_ADDR(data_021044a4), pack_point(pt), DS_ADDR(data_020f018c), 2, hit_va)) {
            s32 h = *DS_PTR(const s32, hit_va);
            if ((h == 0 && self->fec[4] != -1) || (h == 1 && self->fec[5] != -1)) {
                game_audio_play_sfx(0x12, 0);
                self->selected = h + 0x100;
            }
        }
    } else if (!DS_GLOBAL(Touch, data_021044a4).b2 && self->selected != -1) {
        mask = 0;
        if (self->selected >= 0x100) {
            s32 c = 0, bb = 0, aa = 0;
            if (self->tx >= 0 && self->tx < 0x80) {
                aa = 1;
            }
            if (aa && self->ty >= 0x20) {
                bb = 1;
            }
            if (bb && self->ty < 0xe0) {
                c = 1;
            }
            if (c) {
                game_audio_play_sfx(0x11, 0);
                switch (self->selected) {
                    case 0x100:
                        if (self->sel == 3) {
                            mask |= 1 << (self->fec[4] / 2);
                        }
                        func_02082b88(self_va, 4, -1);
                        break;
                    case 0x101:
                        if (self->sel == 5) {
                            mask |= 1 << (self->fec[5] / 2);
                        }
                        func_02082ef0(self_va, -1);
                        break;
                }
            } else {
                game_audio_play_sfx(0x13, 0);
            }
        } else if (self->selected >= 0) {
            s32 c = 0, bb = 0, aa = 0;
            if (self->tx >= 0x88 && self->tx < 0x100) {
                aa = 1;
            }
            if (aa && self->ty >= 0x20) {
                bb = 1;
            }
            if (bb && self->ty < 0xa0) {
                c = 1;
            }
            if (c) {
                game_audio_play_sfx(0x13, 0);
                if (self->sel == 5) {
                    if (self->fec[5] != -1) {
                        mask |= 1 << (self->fec[5] / 2);
                    }
                    func_02082ef0(self_va, self->selected);
                } else {
                    s32 k = (s32)slot_map[self->sel];
                    if (self->fec[k] != -1) {
                        mask |= 1 << (self->fec[k] / 2);
                    }
                    func_02082b88(self_va, k, self->selected);
                }
                mask |= 1 << (self->selected / 2);
                func_020831b0(self_va);
            } else {
                game_audio_play_sfx(0x11, 0);
            }
        }
        for (i = 0; i < 3; i++) {
            s32 k = i + self->tab[self->sel];
            if (mask & (1 << k)) {
                func_02081eac(self_va, k);
            }
        }
        {
            ds_ptr st_va = DS_GLOBAL(StateMgr, data_02102900).cur;
            State *st = (st_va != 0u) ? DS_PTR(State, st_va) : NULL;
            s32 t     = (st != NULL) ? st->f4 : 0;
            if (t == 9) {
                st->f28 = 1;
            }
        }
        self->selected = -1;
    }

    {
        s32 k;
        for (k = 0; k < 5; k++) {
            Button *bb = DS_PTR(Button, self->btn[k]);
            if (bb->timer != 0) {
                bb->timer--;
                if (bb->timer == 0) {
                    ShortPair *pair = DS_PTR(ShortPair, pair_va);
                    bb->timer = 0;
                    bytes.f00 = (u8)bb->f8;
                    bytes.f01 = (u8)bb->fa;
                    bytes.f02 = (u8)bb->fc;
                    bytes.f03 = (u8)bb->fe;
                    pair->f00 = bb->f4;
                    pair->f02 = bb->f6;
                    func_02054c80(out_va, bb->f0, 0x59eu, 0x10du, 1u, 0x10u, 0u, 0u, pair_va, pack_byte4(bytes));
                }
            }
            if (DS_GLOBAL(Touch, data_021044a4).b2) {
                u8 bh  = bb->h;
                u8 bw  = bb->w;
                u16 by = bb->y;
                u16 bx = bb->x;
                u16 py = DS_GLOBAL(Touch, data_021044a4).f2c;
                u16 px = DS_GLOBAL(Touch, data_021044a4).f2a;
                if (px >= bx && px < bx + bw && py >= by && py < by + bh) {
                    if (DS_GLOBAL(Touch, data_021044a4).b4) {
                        ShortPair *pair2 = DS_PTR(ShortPair, pair_va);
                        bytes2.f00 = (u8)(bb->f8 + bb->fc);
                        bytes2.f01 = (u8)bb->fa;
                        bytes2.f02 = (u8)bb->fc;
                        bytes2.f03 = (u8)bb->fe;
                        pair2->f00 = bb->f4;
                        pair2->f02 = bb->f6;
                        func_02054c80(out_va, bb->f0, 0x59eu, 0x10du, 1u, 0x10u, 0u, 0u, pair_va, pack_byte4(bytes2));
                        bb->timer  = 5;
                    } else if (bb->timer == 1) {
                        bb->timer = 2;
                    }
                }
            }
        }
    }

    if (DS_PTR(const Button, self->btn[0])->timer == 5) {
        func_02081bf0(self_va, -1);
        game_audio_play_sfx(0xb6, 0);
    } else if (DS_PTR(const Button, self->btn[1])->timer == 5) {
        func_02081bf0(self_va, 1);
        game_audio_play_sfx(0xb6, 0);
    } else if (DS_PTR(const Button, self->btn[2])->timer == 5) {
        func_02081a10(self_va);
        game_audio_play_sfx(0xb4, 0);
    } else if (DS_PTR(const Button, self->btn[4])->timer == 5) {
        game_audio_play_sfx(0xb4, 0);
        func_02081994(self_va, func_0207fcc0());
        color_set(DS_PTR(Color6, DS_ADDR(data_02104d48)), &colors[func_0207fcc0()]);
        color_set(&colors[func_0207fcc0()], &self->color);
        game_state_request_transition((s32)DS_ADDR(data_02102900), 0x1f, 0, 0, 0, 0);
        game_state_request_transition((s32)DS_ADDR(data_02102900), 0xc, 1, 0, 0, 0);
        game_display_clear_control_bits(DS_ADDR(data_02101b98), 0x100);
    } else if (DS_PTR(const Button, self->btn[3])->timer == 5) {
        game_audio_play_sfx(0xb5, 0);
        color_set(&colors[func_0207fcc0()], &self->color);
        game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 4, 0xe, 1);
        game_state_request_transition((s32)DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
        game_display_clear_control_bits(DS_ADDR(data_02101b98), 0x100);
    }

    if (self->f124 != 0) {
        if ((self->f124 < 0 ? -self->f124 : self->f124) <= 5) {
            s32 base = ((self->tab[self->sel] + 3) % 4) * 2;
            s32 base1;
            ds_ptr pp;

            pp = self->back[base];
            if (pp != 0u) {
                DS_VCALL(pp, 0x04u, void (*)(ds_ptr), pp);
            }
            self->back[base] = 0u;
            base1            = base + 1;
            pp               = self->back[base1];
            if (pp != 0u) {
                DS_VCALL(pp, 0x04u, void (*)(ds_ptr), pp);
            }
            self->back[base1] = 0u;
            pp                = self->front[base];
            if (pp != 0u) {
                DS_PTR(Part, pp)->f8 |= 2u;
                self->front[base] = 0u;
            }
            pp = self->front[base1];
            if (pp != 0u) {
                DS_PTR(Part, pp)->f8 |= 2u;
                self->front[base1] = 0u;
            }
            func_02067c68(self_va + 0x60u);
            func_02067c68(self_va + 0x68u);
            self->f124 = 0;
            if (self->f12c != 0) {
                func_02081bf0(self_va, self->f12c);
                self->f12c = 0;
            }
        } else if (self->f124 < 0) {
            self->f124 += 5;
        } else {
            self->f124 -= 5;
        }
    }

    if (self->f130 != 0) {
        Part *model_p;
        n = func_0207fcc0();
        m = self->model;
        if (m != 0u) {
            DS_VCALL(m, 0x04u, void (*)(ds_ptr), m);
        }
        self->model = 0u;
        func_02081994(self_va, n);
        m = func_0205e80c(0x834u, 3u, 4);
        if (m != 0u) {
            Record *rec = DS_PTR(Record, rec_va);
            rec->pos.x   = 0;
            rec->pos.y   = 0;
            rec->pos.z   = 0;
            rec->scale.x = 0x1000;
            rec->scale.y = 0x1000;
            rec->scale.z = 0x1000;
            rec->rot.x.v = 0;
            rec->rot.y.v = 0;
            rec->rot.z.v = 0;
            rec->fcc     = 1;
            rec->fcd     = 1;
            m            = game_actor_init_playable(m, 1, n + 0x49, 0, 1, rec_va);
        }
        self->model = m;
        func_0202c498(m + 0x5e0u, 0xb);
        game_actor_clear_slot_flag((s32)self->model, 4);
        game_actor_clear_slot_flag((s32)self->model, 5);
        model_p = DS_PTR(Part, self->model);
        model_p->f186 &= (u16)~2u;
        {
            s32 j;
            for (j = 0; j < 10; j++) {
                ds_ptr c_va = model_p->slots[j].child;
                if (c_va != 0u) {
                    DS_PTR(Child, c_va)->fb2 &= (u16)~2u;
                }
            }
        }
        DS_VCALL(self->model, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->model, 0x63, 0, 1, 0);
        model_p->f14e &= (u16)~1u;
        for (i = 0; i < 10; i++) {
            ds_ptr c_va = model_p->slots[i].child;
            if (c_va != 0u) {
                DS_PTR(Child, c_va)->f7a &= (u16)~1u;
            }
        }
        a.x = 0xae000;
        a.y = 0x30000;
        a.z = -0xc8000;
        pv  = &a;
        part_set_pos(model_p, pv);
        {
            sc.x = 0xb000;
            sc.y = 0xb000;
            sc.z = 0xb000;
            pv   = &sc;
            part_set_scale(model_p, pv);
        }
        model_p->f8 &= ~0x20u;
        self->f130 = 0;
    }
    {
        Part *model_p = DS_PTR(Part, self->model);
        model_p->slots[0].f27 = 0;
        model_p->slots[1].f27 = 0;
    }
    func_02082648(self_va);
    self->tx = (s16)DS_GLOBAL(Touch, data_021044a4).f2a;
    self->ty = (s16)DS_GLOBAL(Touch, data_021044a4).f2c;
    ds_stack_restore(mark);
}
