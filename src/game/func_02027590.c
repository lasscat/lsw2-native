/* Converted from lsw2-cpp (func_02027590) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fx;

typedef struct {
    u16 v;} Angle;

typedef struct {
    Fx x;
    Fx y;
    Fx z;} VecFx;

typedef struct {
    u16 f0;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;} OutVec;

typedef struct {
    u8 pad0[0xb0];
    VecFx pos;
    u8 padbc[0xca - 0xbc];
    Angle yaw;} Entity;

static inline void vec_set(s32 *v, s32 x, s32 y, s32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline u16 fx_atan2(Fx x, Fx z) {
    return func_020985d8(x.v, z.v);
}

void func_02027590(ds_ptr out_va, ds_ptr ent_va, ds_ptr pos_va) {
    OutVec *out = (out_va != 0u) ? DS_PTR(OutVec, out_va) : NULL;
    Entity *ent = (ent_va != 0u) ? DS_PTR(Entity, ent_va) : NULL;
    VecFx *pos = (pos_va != 0u) ? DS_PTR(VecFx, pos_va) : NULL;
    Angle h;
    Fx md;
    s32 dist;
    Fx qz;
    Fx qx;
    VecFx d;
    u16 yaw;

    md.v = 0x14000;
    func_0202732c(out);
    vec_set((s32 *) &d, pos->x.v - ent->pos.x.v, pos->y.v - ent->pos.y.v, pos->z.v - ent->pos.z.v);
    qz      = d.z;
    qx      = d.x;
    yaw     = fx_atan2(qx, qz);
    h       = ent->yaw;
    dist    = 0;
    out->f0 = yaw - h.v;
    out->f5 = 100;
    if (func_0200f5d0(&ent->pos, pos, md, &dist) != 0) {
        if (dist < 0xE1000) {
            out->f2 = 0;
        } else {
            out->f5 = 0;
        }
    } else {
        out->f2 = 1;
    }
    out->f4 = 100;
}
