/* Converted from lsw2-cpp (func_02049cf4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    u8 unknown00[8];
    u32 flags;
    u8 unknown0c[0xa4];
    Vec3 position;
    u8 unknownbc[0xc];
    u16 rotation[4];} Actor;

typedef struct {
    u8 unknown00[8];
    u32 flags;
    u8 unknown0c[0x1c8];} Link;

typedef struct {
    ds_ptr link;
    s32 height;
    u8 corner;} Segment;

typedef struct {
    ds_ptr owner;
    u32 unknown04;
    Segment segs[8];
    u8 count;} Chain;

typedef struct {
    u8 unknown00[4];
    ds_ptr actor;
    u8 unknown08[0x2c];
    ds_ptr chain;} Self;

typedef enum Visibility {
    VIS_HIDDEN,
    VIS_SHOWN
} Visibility;

static inline s32 fx_sin(u16 a) {
    return DS_PTR(const s16, DS_ADDR(data_020f88c4))[(a >> 4) * 2];
}

static inline s32 fx_cos(u16 a) {
    return DS_PTR(const s16, DS_ADDR(data_020f88c4))[(a >> 4) * 2 + 1];
}

static inline s32 fx_mul(s32 a, s32 b) {
    return ((s64) a * b + 0x800) >> 12;
}

static inline s32 chain_update(Self *self, ds_ptr box_va, int dx, int t) {
    Chain *chain = DS_PTR(Chain, self->chain);
    Vec3 *box = DS_PTR(Vec3, box_va);
    Segment *last;
    Segment *seg;
    ds_ptr link_va;
    s32 lim;
    s32 rem;
    s32 add;
    s32 sx;
    s32 sz;

    // FAKE: obj is reused for the chain so its register is chosen after the rotated z (register order only)
    last = &chain->segs[chain->count - 1];
    add  = 4;
    rem  = 4;

    lim = box->x;
    sx  = 0;
    if (dx < -lim) {
        sx--;
    } else if (dx > lim) {
        sx = 1;
    }
    lim = box->z;
    if (t < -lim) {
        sz = -1;
    } else if (t > lim) {
        sz = 1;
    } else {
        sz = 0;
    }

    switch (last->corner) {
        case 0:
            if (sx == 0 && sz == 1) {
                add = 3;
            } else if (sx == 1 && sz == 0) {
                add = 1;
            }
            if (sx == -1 && sz == -1) {
                rem = 0;
            }
            break;
        case 1:
            if (sx == 0 && sz == 1) {
                add = 2;
            } else if (sx == -1 && sz == 0) {
                add = 0;
            }
            if (sx == 1 && sz == -1) {
                rem = 1;
            }
            break;
        case 2:
            if (sx == 0 && sz == -1) {
                add = 1;
            } else if (sx == -1 && sz == 0) {
                add = 3;
            }
            if (sx == 1 && sz == 1) {
                rem = 2;
            }
            break;
        case 3:
            if (sx == 0 && sz == -1) {
                add = 0;
            } else if (sx == 1 && sz == 0) {
                add = 2;
            }
            if (sx == -1 && sz == 1) {
                rem = 3;
            }
            break;
        case 4:
            break;
    }

    if (add != 4 && (chain->count < 2 || add != chain->segs[chain->count - 2].corner)) {
        if (chain->count >= 8) {
            return 1;
        }
        seg         = &chain->segs[chain->count];
        seg->corner = add;
        link_va     = func_0205e80c(0x1d4, 0, 4);
        if (link_va != 0u) {
            link_va = func_02001a78(link_va, 0x2d,
                                     (DS_FIELD_R(u32, self->actor, 8) & 0x80000000u) ? VIS_HIDDEN : VIS_SHOWN);
        }
        seg->link   = link_va;
        seg->height = (chain->count / 2 + 1) * 0x1000;
        chain->count++;
    } else if (rem != 4 && chain->count >= 2 && rem == chain->segs[chain->count - 1].corner) {
        chain->count--;
        DS_FIELD_W(u32, chain->segs[chain->count].link, 8,
                   DS_FIELD_R(u32, chain->segs[chain->count].link, 8) | 2u);
        chain->segs[chain->count].link = 0u;
    }
    return 0;
}

s32 func_02049cf4(ds_ptr self_va, ds_ptr box) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    int sn;
    int cs;
    int dx;
    int dz;
    int t;
    int u;
    Actor *owner;
    Actor *actor;

    actor = DS_PTR(Actor, self->actor);
    owner = DS_PTR(Actor, DS_FIELD_R(ds_ptr, self->chain, 0));
    sn    = fx_sin(-owner->rotation[1]);
    cs    = fx_cos(-owner->rotation[1]);
    dz    = actor->position.z;
    dz -= owner->position.z;
    dx = actor->position.x;
    dx -= owner->position.x;
    t  = dx;
    u  = fx_mul(dz, sn);
    dx = fx_mul(dx, cs);
    dx += u;
    u = fx_mul(t, sn);
    t = fx_mul(dz, cs);
    t -= u;
    return chain_update(self, box, dx, t);
}
