/* Converted from lsw2-cpp (func_02081eac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;} Vec3;

typedef struct Part {
    ds_ptr vtable;
    u8 pad04[0x8 - 0x4];
    s32 flags;
    u8 pad0c[0xBC - 0xC];
    Vec3 scale;
    u8 padc8[0xD1 - 0xC8];
    u8 dirty;
    u8 padd2[0xD8 - 0xD2];
    u8 sub[4];} Part;

typedef struct Owner {
    u8 pad0[0x28];
    ds_ptr front[8];
    u8 pad1[0xC0 - 0x48];
    ds_ptr back[8];
    u8 pad2[0xEC - 0xE0];
    s32 cur[7];
    s32 sel;
    s32 tab[6];
    s32 f124;
    s32 selected;
    u8 pad3[0x134 - 0x12C];
    ds_ptr lists[5];
    s32 counts[6];
    s32 count5;} Owner;

typedef struct Cfg {
    u8 pad[0x24];
    Vec3 pos;
    Vec3 scale;
    s16 r0;
    s16 r1;
    s16 r2;
    u8 gap[2];
    u8 f44;
    u8 f45;} Cfg;

typedef struct Info {
    u8 pad[4];
    u16 f4;
    u16 f6;} Info;

enum {
    FX32_ONE         = 0x1000, /* 1.0 in 20.12 fixed point (part config scale). */
    FRONT_PART_MODEL = 0x20F,  /* Model id of the overlay part put in front[slot]. */
    OWN_FRONT  = 0x28,
    OWN_BACK   = 0xC0,
    OWN_CUR    = 0xEC,
    OWN_SEL    = 0x108,
    OWN_LISTS  = 0x134,
    OWN_COUNTS = 0x148,
    OWN_COUNT5 = 0x160,
    PART_FLAGS = 0x08,
    PART_SCALE = 0xBC,
    PART_DIRTY = 0xD1,
    PART_SUB   = 0xD8
};

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void part_set_scale(ds_ptr p, const Vec3 *v) {
    Vec3 scale = DS_FIELD_R(Vec3, p, PART_SCALE);
    if (vec_ne(&scale, v)) {
        vec_set(&scale, v);
        DS_FIELD_W(Vec3, p, PART_SCALE, scale);
        DS_FIELD_W(u8, p, PART_DIRTY, 1);
    }
}

static inline void part_set_scale_all(ds_ptr p, s32 s) {
    Vec3 v;
    Vec3 *pv = &v;
    pv->x    = s;
    pv->y    = s;
    pv->z    = s;
    part_set_scale(p, pv);
}

static inline ds_ptr part_new(s32 id) {
    ds_ptr p = (ds_ptr)func_0205e80c(0x1BC, 3, 4);
    if (p != 0) {
        ds_ptr mark = ds_stack_mark();
        ds_ptr cfg_va = ds_stack_alloc(sizeof(Cfg));
        Cfg *cfg = DS_PTR(Cfg, cfg_va);
        cfg->pos.x   = 0;
        cfg->pos.y   = 0;
        cfg->pos.z   = 0;
        cfg->scale.x = FX32_ONE;
        cfg->scale.y = FX32_ONE;
        cfg->scale.z = FX32_ONE;
        cfg->r0      = 0;
        cfg->r1      = 0;
        cfg->r2      = 0;
        cfg->f44     = 1;
        cfg->f45     = 1;
        p = func_0200ff50(p, 4, id, 1, (s32)cfg_va);
        ds_stack_restore(mark);
    }
    return p;
}

static inline void front_release(ds_ptr o, s32 slot) {
    u32 off = (u32)OWN_FRONT + (u32)slot * 4u;
    ds_ptr f = DS_FIELD_R(ds_ptr, o, off);
    if (f != 0) {
        u32 flags = (u32)DS_FIELD_R(s32, f, PART_FLAGS) | 2u;
        DS_FIELD_W(s32, f, PART_FLAGS, (s32)flags);
        DS_FIELD_W(ds_ptr, o, off, 0);
    }
}

static inline ds_ptr cur_player(void) {
    u32 sel = (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A);
    return DS_FIELD_R(ds_ptr, (ds_ptr)(DS_ADDR(data_0210930c) + sel * 4u), 0x4C);
}

/* Rebuilds the two display slots of list row `row` (slots (row % 4) * 2 and +1):
 * releases the old back part (vtable slot 0x04) and flags/clears the front part,
 * then, for each in-range entry that is not the current one, creates a new back part
 * for the entry's model and sets its uniform scale (0x5000 on page 5, else the
 * per-page DS_ADDR(data_020ff2d4) value). When either player check (func_0208d854 /
 * func_0208da5c, func_0208da0c on page 5) fails, a FRONT_PART_MODEL part is
 * created in front[slot]. `tint` (cleared for some page-0 ids) gates the
 * func_0201ca1c / func_0201c858 colour setup on the new back part. */
void func_02081eac(ds_ptr self, s32 row) {
    s32 id;
    u16 model;
    s32 idx;
    s32 count;
    s32 n;
    s32 i;
    s32 k;
    ds_ptr info;
    u8 tint;
    s32 start;
    s32 slot;

    if (DS_FIELD_R(s32, self, OWN_SEL) == 5) {
        count = DS_FIELD_R(s32, self, OWN_COUNT5);
    } else {
        k = (s32)DS_FIELD_R(u8, DS_ADDR(data_020f020c),
                            (u32)DS_FIELD_R(s32, self, OWN_SEL));
        count = DS_FIELD_R(s32, self, (u32)OWN_COUNTS + (u32)k * 4u);
    }
    idx   = row * 2;
    start = idx;
    n     = 2;
    if (idx + 2 > count) {
        n = count - idx;
    }
    slot = (row % 4) * 2;
    for (i = 0; i < 2; slot++, idx++, i++) {
        u32 slot_off = (u32)OWN_BACK + (u32)slot * 4u;
        u32 front_off = (u32)OWN_FRONT + (u32)slot * 4u;
        ds_ptr p = DS_FIELD_R(ds_ptr, self, slot_off);

        if (p != 0) {
            DS_VCALL(p, 0x04u, void (*)(ds_ptr), p);
        }
        DS_FIELD_W(ds_ptr, self, slot_off, 0);
        front_release(self, slot);
        if (i >= n) {
            continue;
        }
        if (DS_FIELD_R(s32, self, OWN_SEL) == 5) {
            s32 id5;
            s32 model5;

            if (DS_FIELD_R(s32, self, (u32)OWN_CUR + 5u * 4u) == idx) {
                continue;
            }
            if (idx >= DS_FIELD_R(s32, self, OWN_COUNT5)) {
                continue;
            }
            id5              = (s32)func_02083340(self, idx);
            model5           = func_020833b0(self, idx);
            DS_FIELD_W(ds_ptr, self, slot_off, part_new(model5));
            p = DS_FIELD_R(ds_ptr, self, slot_off);
            DS_VCALL(p, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), p, 0x61, 1, 1, 0);
            part_set_scale_all(p, 0x5000);
            if (func_0208da0c(id5, cur_player()) != 0) {
                continue;
            }
            front_release(self, slot);
            p = part_new(FRONT_PART_MODEL);
            DS_FIELD_W(ds_ptr, self, front_off, p);
            part_set_scale_all(p, 0x5000);
        } else {
            ds_ptr list;
            ds_ptr back;
            ds_ptr page_scale;

            k = (s32)DS_FIELD_R(u8, DS_ADDR(data_020f020c),
                                (u32)DS_FIELD_R(s32, self, OWN_SEL));
            if (DS_FIELD_R(s32, self, (u32)OWN_CUR + (u32)k * 4u) == idx) {
                continue;
            }
            if (idx >= DS_FIELD_R(s32, self, (u32)OWN_COUNTS + (u32)k * 4u)) {
                continue;
            }
            list  = DS_FIELD_R(ds_ptr, self, (u32)OWN_LISTS + (u32)k * 4u);
            id    = (s32)DS_FIELD_R(u8, list, (u32)(start + i));
            info  = func_0208dad8((u32)id);
            model = DS_FIELD_R(u16, info, 4);
            tint  = 1;
            /* The frozen header declares both checks void while ARM branches on
             * their r0. Reinterpret each through a local union whose call
             * expression keeps the exact ARM callee name; no shared prototype,
             * helper function or macro is introduced. */
            {
                union { void (*vf)(s32, s32); s32 (*func_0208d854)(s32, s32); } u854;
                union { void (*vf)(s32, s32); s32 (*func_0208da5c)(s32, s32); } u5c;

                u854.vf = func_0208d854;
                u5c.vf  = func_0208da5c;
                if (u854.func_0208d854(id, (s32)cur_player()) == 0 ||
                    u5c.func_0208da5c(id, (s32)cur_player()) == 0) {
                    front_release(self, slot);
                    p = part_new(FRONT_PART_MODEL);
                    DS_FIELD_W(ds_ptr, self, front_off, p);
                    page_scale = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ff2d4), (u32)k * 4u);
                    part_set_scale_all(p, (s32)page_scale);
                }
            }
            switch (k) {
                case 0:
                    if (id == 5) {
                        model = 0x258;
                    } else if (id == 0xC) {
                        model = 0x25E;
                    } else if (id == 0xB) {
                        model = 0x259;
                        tint  = 0;
                    } else if (id == 0x29) {
                        model = 0x25A;
                        tint  = 0;
                    } else if (model == 0x276) {
                        model = 0x257;
                    }
                    break;
                case 1:
                    if (id == 0x49 || id == 0x69) {
                        model = 0x25D;
                    } else if (id == 0x47) {
                        model = 0x260;
                    } else if (id == 0x5E) {
                        model = 0x262;
                    } else {
                        model = 0x25C;
                    }
                    break;
                case 2:
                    if (id == 0x87) {
                        model = 0x25F;
                    } else if (id == 0xA3) {
                        model = 0x261;
                    } else {
                        model = 0x25B;
                    }
                    break;
                case 3:
                    if (model == 0x276) {
                        model = 0x1A8;
                    }
                    if (model == 0x1C1) {
                        model = 0x257;
                    }
                    break;
                case 4:
                    if (model == 0x276) {
                        model = 0x1D9;
                    }
                    break;
            }
            DS_FIELD_W(ds_ptr, self, slot_off, part_new(model));
            back = DS_FIELD_R(ds_ptr, self, slot_off);
            if (tint) {
                ds_ptr mark;
                ds_ptr buf_va;

                mark   = ds_stack_mark();
                buf_va = ds_stack_alloc(sizeof(u16) * 6u);
                func_020ab40c((s32)(back + PART_SUB), func_0201ca1c(model));
                func_0201c778(buf_va);
                if (DS_FIELD_R(u16, info, 6) != 0xFFFFu) {
                    func_0201c858(buf_va, 0, DS_FIELD_R(u16, info, 6));
                }
                func_020ab574((ds_ptr)(back + PART_SUB), (s32)buf_va, 1);
                ds_stack_restore(mark);
            }
            DS_VCALL(back, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), back, 0x61, 1, 1, 0);
            page_scale = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ff2d4), (u32)k * 4u);
            part_set_scale_all(back, (s32)page_scale);
        }
    }
}
