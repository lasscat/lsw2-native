/* Converted from lsw2-cpp (func_0202abc8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fx;

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    Fx x;
    Fx y;
    Fx z;} VecFx;

static inline void vec_set(s32 *v, s32 x, s32 y, s32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline u16 fx_atan2(Fx x, Fx z) {
    return (u16) func_020985d8(x.v, z.v);
}

void func_0202abc8(ds_ptr self, ds_ptr ctx) {
    u16 yaw;
    VecFx d;
    UnkVal md;
    Fx qz;
    Fx qx;
    s32 done;

    done = 1;
    if (DS_FIELD_R(u8, ctx, 0x40) == 0) {
        md.v = 0x5000;
        if (func_0201eec4(ctx + 0xb0, self + 0x64, md.v) == 0) {
            done = 0;
        }
    }
    if (done != 0) {
        DS_FIELD_W(u8, self, 0x8c, 2);
        return;
    }
    vec_set((s32 *) &d, DS_FIELD_R(s32, self, 0x64) - DS_FIELD_R(s32, ctx, 0xb0),
            DS_FIELD_R(s32, self, 0x68) - DS_FIELD_R(s32, ctx, 0xb4),
            DS_FIELD_R(s32, self, 0x6c) - DS_FIELD_R(s32, ctx, 0xb8));
    qz  = d.z;
    qx  = d.x;
    yaw = fx_atan2(qx, qz);
    {
        ds_ptr mark = ds_stack_mark();
        ds_ptr yaw_va = ds_stack_alloc(2u);
        DS_FIELD_W(u16, yaw_va, 0, (u16)yaw);
        func_0204a5f8(ctx + 0x5ce, yaw_va);
        ds_stack_restore(mark);
    }
    DS_FIELD_W(u16, ctx, 0x5ce, DS_FIELD_R(u16, ctx, 0x5ce) | 2u);
    DS_FIELD_W(u16, ctx, 0x5d2,
               DS_FIELD_R(u16, ctx, 0x5ce) & (DS_FIELD_R(u16, ctx, 0x5ce) ^ DS_FIELD_R(u16, ctx, 0x5d0)));
    DS_FIELD_W(u16, ctx, 0x5d4,
               DS_FIELD_R(u16, ctx, 0x5d0) & (DS_FIELD_R(u16, ctx, 0x5ce) ^ DS_FIELD_R(u16, ctx, 0x5d0)));
}
