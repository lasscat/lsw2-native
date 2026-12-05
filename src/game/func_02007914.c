/* Converted from lsw2-cpp (func_02007914) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;
} UnkVal;

typedef struct {
    s32 v;
} Fx;

typedef struct {
    Fx x;
    Fx y;
    Fx z;
} Vec3;

typedef struct Obj {
    ds_ptr vtable;
    u8 pad04[4];
    u32 flags;
    u16 type;
    u8 pad0e[0x76];
    s32 f84;
    u8 pad88[0x28];
    Vec3 pos;
} Obj;

typedef struct Node {
    ds_ptr obj;
    ds_ptr next;
} Node;

typedef struct {
    u8 pad[4];
    ds_ptr head;
    u8 pad08[0x30];
} ListSlot;

enum {
    SQRTCNT_64BIT        = 1,
    SQRTCNT_BUSY         = 0x8000,
    ACTOR_FLAGS_SKIP     = 0x802,
    ACTOR_KIND_STATEFUL  = 4,
    ACTOR_STATE_REQUIRED = 0x10,
    ANGLE_30_DEG         = 0x1555,
    ANGLE_60_DEG         = 0x2aaa
};

static inline UnkVal make_unkval(u16 x) {
    UnkVal u;
    u.v = x;
    return u;
}

/* Angle (0x10000 = full turn) of the horizontal offset (v->x, z). */
static inline UnkVal ang_yaw2(Fx z, const Vec3 *v) {
    Fx x = v->x;
    return make_unkval((u16)func_020985d8(x.v, z.v));
}

/* Yaw of the offset v. */
static inline UnkVal ang_yaw(const Vec3 *v) {
    return ang_yaw2(v->z, v);
}

static inline s32 iabs(s32 v) {
    return v < 0 ? -v : v;
}

static inline u16 ang_absdiff(UnkVal a, UnkVal b) {
    return (u16)iabs((s16)(u16)(a.v - b.v));
}

static inline bool ang_within(UnkVal ref, UnkVal a, UnkVal lim) {
    return ang_absdiff(ref, a) < lim.v;
}

/* Negated angle of y over the horizontal length h. */
static inline UnkVal ang_elev(Fx y, s32 h) {
    return make_unkval((u16)(-(u16)func_020985d8(y.v, h)));
}

static inline UnkVal ang_pitch(const Vec3 *v, s32 h) {
    return ang_elev(v->y, h);
}

/* ds_sqrt(x*x + z*z) for fx32 x, z via the SQRT unit: the 64-bit square sum is
   shifted to 26 fraction bits, the 32-bit root rounded back to 12. */
static inline s32 HorizontalLength(s32 x, s32 z) {
    s64 t = (s64)x * x;
    t += (s64)z * z;
    DS_MMIO_W16(DS_REG_SQRTCNT, SQRTCNT_64BIT);
    DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)t << 2);
    while (DS_MMIO_R16(DS_REG_SQRTCNT) & SQRTCNT_BUSY) {
    }
    return (s32)(DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1u) >> 1;
}

static inline u16 ang_abs(UnkVal a) {
    return (u16)iabs((s16)(u16)(0u - a.v));
}

/*
 * Scans the current actor list (DS_ADDR(data_021019f4) entry DS_GLOBAL(s32, data_027e02a4), 0x38-byte
 * records) around self, comparing squared distances of the >>12 position
 * offsets. Type 0x10: nearest goes to *out1. Type 1 (not self): nearest within
 * 60 degrees of facing (best3). Types in a3 within 60 degrees: *out2. Types 1-2
 * must pass func_02095eb8 on both get_kind() values, or self is type 1 and the
 * actor's get_kind() is 8 or 9; then an elevation within 60 degrees and a yaw
 * within 60 (type 4: 30) degrees select *out3. With a2 set, an out-of-cone
 * candidate is kept while no in-cone one was found. best3 replaces *out2 when
 * closer than 0x40 and *out2 is empty or out-of-cone.
 */
void func_02007914(ds_ptr self_va, s32 facing, s32 a2, s32 a3, ds_ptr out1_va, ds_ptr out2_va, ds_ptr out3_va) {
    Obj *self      = DS_PTR(Obj, self_va);
    UnkVal face    = make_unkval((u16)facing);
    ds_ptr *out1   = (out1_va != 0u) ? DS_PTR(ds_ptr, out1_va) : NULL;
    ds_ptr *out2   = (out2_va != 0u) ? DS_PTR(ds_ptr, out2_va) : NULL;
    ds_ptr *out3   = (out3_va != 0u) ? DS_PTR(ds_ptr, out3_va) : NULL;
    ds_ptr best0   = 0u;
    ds_ptr best1   = 0u;
    ds_ptr best2   = 0u;
    ds_ptr best3   = 0u;
    s32 dist0;
    s32 dist1;
    s32 dist2;
    s32 dist3;
    bool flag1;
    bool flag2;
    ds_ptr node_va;
    s32 dsq;
    ds_ptr o_va;
    Vec3 d;
    u16 type;

    dist2 = 0x9c4;
    dist3 = dist2;
    dist0 = 0x4c9;
    dist1 = 0x40;
    if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad0u), 0x50u) != 0u) {
        dist3 = dist2 * 4;
    }
    flag1 = true;
    flag2 = true;

    for (node_va = DS_PTR(ListSlot, DS_ADDR(data_021019f4))[DS_GLOBAL(s32, data_027e02a4)].head;
         node_va != 0u;
         node_va = DS_PTR(Node, node_va)->next) {
        Obj *o;
        o_va = DS_PTR(Node, node_va)->obj;
        o    = DS_PTR(Obj, o_va);
        type = o->type;
        if ((type & 0x17u) == 0u) {
            continue;
        }
        if ((o->flags & ACTOR_FLAGS_SKIP) != 0u) {
            continue;
        }
        d.z.v = o->pos.z.v - self->pos.z.v;
        d.y.v = o->pos.y.v - self->pos.y.v;
        d.x.v = o->pos.x.v - self->pos.x.v;
        dsq   = (d.x.v >> 12) * (d.x.v >> 12) + (d.y.v >> 12) * (d.y.v >> 12) + (d.z.v >> 12) * (d.z.v >> 12);
        if (type == 0x10u) {
            if (dsq < dist0) {
                dist0 = dsq;
                best0 = o_va;
            }
            continue;
        }
        if (type == 1u) {
            if (dsq < dist3 && o_va != self_va) {
                if (ang_within(face, ang_yaw(&d), make_unkval(ANGLE_60_DEG))) {
                    dist3 = dsq;
                    best3 = o_va;
                }
            }
            continue;
        }
        if (type == ACTOR_KIND_STATEFUL && o->f84 != ACTOR_STATE_REQUIRED) {
            continue;
        }
        if (dsq < dist1 && (a3 & (s32)type) != 0) {
            if (ang_within(face, ang_yaw(&d), make_unkval(ANGLE_60_DEG))) {
                flag1 = false;
                dist1 = dsq;
                best1 = o_va;
            } else if (a2 != 0 && flag1) {
                flag1 = true;
                dist1 = dsq;
                best1 = o_va;
            }
        }
        if ((u32)(o->type - 1u) <= 1u) {
            if (func_02095eb8(DS_ADDR(data_0210786c),
                              DS_VCALL(self_va, 0x44u, s32 (*)(ds_ptr), self_va),
                              DS_VCALL(o_va, 0x44u, s32 (*)(ds_ptr), o_va)) == 0) {
                if (self->type != 1u) {
                    continue;
                }
                if (DS_VCALL(o_va, 0x44u, s32 (*)(ds_ptr), o_va) != 9 &&
                    DS_VCALL(o_va, 0x44u, s32 (*)(ds_ptr), o_va) != 8) {
                    continue;
                }
            }
        }
        {
            s32 ok = dsq < dist2;
            if (ok) {
                ok = ang_abs(ang_pitch(&d, HorizontalLength(d.x.v, d.z.v))) < ANGLE_60_DEG;
            }
            if (ok) {
                UnkVal lim;
                if (o->type == ACTOR_KIND_STATEFUL) {
                    lim = make_unkval(ANGLE_30_DEG);
                } else {
                    lim = make_unkval(ANGLE_60_DEG);
                }
                if (ang_within(face, ang_yaw(&d), lim)) {
                    dist2 = dsq;
                    best2 = o_va;
                    flag2 = false;
                } else if (a2 != 0 && flag2) {
                    dist2 = dsq;
                    best2 = o_va;
                    flag2 = true;
                }
            }
        }
    }

    if (best3 != 0u) {
        if (dist3 < 0x40) {
            if (best1 == 0u || flag1) {
                best1 = best3;
            }
        } else if (out3 != NULL && *out3 == 0u) {
            *out3 = best3;
        }
    }
    if (out1 != NULL) {
        *out1 = best0;
    }
    if (out2 != NULL) {
        *out2 = best1;
    }
    if (out3 != NULL) {
        *out3 = best2;
    }
}
