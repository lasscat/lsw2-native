/* Converted from lsw2-cpp (func_02005c44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;
} Fx32;

typedef struct {
    u32 pad0;
    u16 count;
} AnimInfo;

typedef struct {
    s32 first;
    u32 pad4;
    ds_ptr info;
} Anim;

typedef struct Actor {
    ds_ptr vtable;
    u8 pad4[0x70];
    ds_ptr anim;
    u8 pad78[0x34];
    u16 id;
} Actor;

typedef struct {
    ds_ptr actor;
    u8 pad4[0xa];
    u8 hidden;
    u8 padf[0x19];
} Slot;

typedef struct Obj {
    ds_ptr vtable;
    u8 pad4[0xd0];
    u8 sub[0xac];
    u16 mode;
    u8 pad182[0x4e];
    Slot slots[12];
    u8 pad3b0[0x313];
    u8 level;
    u8 flags;
    u8 pad6c5[0x23];
    u16 counts[8];
} Obj;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[8];
    ds_ptr tabC;
    ds_ptr tab10;
    u8 pad14[0x10];
} LevelInfo;

typedef struct {
    u8 a;
    u8 b;
} BytePair;

typedef struct {
    u8 pad0[0x1c];
    ds_ptr tab1c;
    ds_ptr tab20;
} Cfg;

typedef struct {
    u8 data[8];
} SndEnt;

typedef struct {
    u16 v[5];
} Key5;

enum {
    FRAME_UNSET = -0x1000, /* frame not yet taken from an actor's animation */
    FX32_SHIFT  = 12,      /* fx32 fraction bits */
    FX32_ONE    = 0x1000   /* 1.0 in fx32 */
};

/*
 * Vtable slot 0x24 override (data_020fccc8 / data_020fcf28; base func_020107c8).
 * Remaps type 6/1/0 to 11/10/9 under a flag/level condition, then looks up a u16
 * key through the level tables, the config table and the per-mode tables. Returns
 * early if no key is found. For the listed modes, each visible slot actor is played
 * with a per-actor key (optionally overridden through func_020061bc). The first
 * actor's animation start frame is taken; later actors get that frame, clamped to
 * their last frame (count << 12 minus 1.0), via func_0209f948. Finally self->play
 * runs with the key, and if a frame was taken it is also applied to self->sub.
 * a2/a3/a4 are passed through unchanged to every play() call.
 */
void func_02005c44(ds_ptr self_va, s32 type, u16 a2, u16 a3, u8 a4) {
    Obj *self = DS_PTR(Obj, self_va);
    const LevelInfo *levels = DS_PTR(LevelInfo, DS_ADDR(data_020f6ba8));
    const BytePair *pairs = DS_PTR(BytePair, DS_ADDR(data_020ee04c));
    s32 mode;
    ds_ptr key_va = 0u;
    Fx32 frame;
    frame.v = FRAME_UNSET;

    switch (type) {
        case 6:
            if (((self->flags & 2u) && !(self->flags & 1u)) || (u32)(self->level - 0x26u) <= 1u) {
                type = 11;
            }
            break;
        case 1:
            if (((self->flags & 2u) && !(self->flags & 1u)) || (u32)(self->level - 0x26u) <= 1u) {
                type = 10;
            }
            break;
        case 0:
            if (((self->flags & 2u) && !(self->flags & 1u)) || (u32)(self->level - 0x26u) <= 1u) {
                type = 9;
            }
            break;
    }

    if (levels[self->level].tab10 != 0u) {
        key_va = (ds_ptr)func_02010c0c(levels[self->level].tab10, type);
    }
    if (key_va == 0u) {
        u16 id = self->counts[pairs[type].b];
        if (id != 0xfau) {
            ds_ptr cfg_va = func_0208dad8((u32)id);
            Cfg *cfg = DS_PTR(Cfg, cfg_va);
            if (cfg->tab1c != 0u) {
                key_va = (ds_ptr)func_02010c0c(cfg->tab1c, type);
            }
        }
    }
    if (key_va == 0u && levels[self->level].tabC != 0u) {
        key_va = (ds_ptr)func_02010c0c(levels[self->level].tabC, type);
    }
    if (key_va == 0u) {
        key_va = (ds_ptr)func_02010c0c(DS_ADDR(data_020eb7b8) + (u32)self->mode * (u32)sizeof(SndEnt), type);
    }

    mode = (s32)self->mode;
    if (mode == 8 || mode == 16 || mode == 20 || mode == 21) {
        u8 kind = levels[self->level].kind;
        if (kind == 2u || kind == 0u) {
            key_va = (ds_ptr)func_02010c0c(DS_ADDR(data_020e9664), type);
            if (key_va == 0u) {
                key_va = (ds_ptr)func_02010c0c(DS_ADDR(data_020e9624), type);
            }
        } else {
            key_va = (ds_ptr)func_02010c0c(DS_ADDR(data_020e9624), type);
            if (key_va == 0u) {
                key_va = (ds_ptr)func_02010c0c(DS_ADDR(data_020e9664), type);
            }
        }
    } else if (mode == 11) {
        key_va = (ds_ptr)func_02010c0c(DS_ADDR(data_020e964c), type);
    }

    if (key_va == 0u) {
        return;
    }

    if (mode == 0 || mode == 1 || mode == 5 || mode == 8 || mode == 11 || mode == 12 || mode == 14 || mode == 15 ||
        mode == 16 || mode == 17 || mode == 20 || mode == 21 || mode == 4) {
        ds_ptr sp_mark = ds_stack_mark();
        ds_ptr out_va  = ds_stack_alloc((u32)sizeof(Key5));
        Key5 *out      = DS_PTR(Key5, out_va);
        const u16 *src = DS_PTR(u16, DS_ADDR(data_020e5c9c));
        Key5 tmpl;
        u32 i;

        tmpl.v[0] = src[8];
        tmpl.v[1] = src[9];
        tmpl.v[2] = src[10];
        tmpl.v[3] = src[11];
        tmpl.v[4] = src[12];
        for (i = 0u; i < 12u; i++) {
            ds_ptr actor_va = self->slots[i].actor;
            if (actor_va != 0u && self->slots[i].hidden == 0u) {
                Actor *actor  = DS_PTR(Actor, actor_va);
                ds_ptr use_va = (ds_ptr)func_02010c54((s32)actor->id, (s32)DS_FIELD_R(u16, key_va, 0u));
                if (i == 0u && self->counts[4] != 0xfau) {
                    ds_ptr cfg_va = func_0208dad8((u32)self->counts[4]);
                    Cfg *cfg      = DS_PTR(Cfg, cfg_va);
                    if (cfg->tab20 != 0u) {
                        s32 found;
                        *out  = tmpl;
                        found = func_020061bc((s32)self_va, out_va, (s32)cfg_va, (s32)key_va);
                        if (found != 0) {
                            use_va = out_va;
                        } else if (levels[self->level].kind == 1u) {
                            key_va = (ds_ptr)func_02010c0c(DS_ADDR(data_020e934c), type);
                            if (key_va == 0u) {
                                key_va = (ds_ptr)func_02010c0c(DS_ADDR(data_020eb7b8), type);
                                if (func_020061bc((s32)self_va, out_va, (s32)cfg_va, (s32)key_va) != 0) {
                                    use_va = out_va;
                                }
                            } else if (func_020061bc((s32)self_va, out_va, (s32)cfg_va, (s32)key_va) != 0) {
                                use_va = out_va;
                            }
                        } else {
                            key_va = (ds_ptr)func_02010c0c(DS_ADDR(data_020eb7b8), type);
                            if (func_020061bc((s32)self_va, out_va, (s32)cfg_va, (s32)key_va) != 0) {
                                use_va = out_va;
                            }
                        }
                    }
                }
                if (use_va != 0u) {
                    DS_VCALL(actor_va, 0x08u, void (*)(ds_ptr, ds_ptr, u16, u16, u8),
                             actor_va, use_va, a2, a3, a4);
                    if (frame.v == FRAME_UNSET) {
                        Anim *anim = (actor->anim != 0u) ? DS_PTR(Anim, actor->anim) : NULL;
                        frame.v    = (anim != NULL) ? anim->first : 0;
                    } else {
                        Anim *anim = (actor->anim != 0u) ? DS_PTR(Anim, actor->anim) : NULL;
                        s32 limit  = (anim != NULL)
                            ? (s32)((u32)DS_PTR(AnimInfo, anim->info)->count << FX32_SHIFT)
                            : 0;
                        if (frame.v >= limit) {
                            frame.v = limit - FX32_ONE;
                        }
                        func_0209f948(actor_va, frame.v);
                    }
                }
            }
        }
        ds_stack_restore(sp_mark);
    }

    DS_VCALL(self_va, 0x28u, void (*)(ds_ptr, ds_ptr, u16, u16, u8), self_va, key_va, a2, a3, a4);
    if (frame.v != FRAME_UNSET) {
        func_0209f948(self_va + 0xd4u, frame.v);
    }
}
