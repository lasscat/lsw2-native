/* Converted from lsw2-cpp (func_020bfc4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Byte offsets from the DS addresses used by the frozen ARM window. */
enum {
    OFF_CTL_RATE    = 0x24,
    OFF_OBJ_POS     = 0x24,
    OFF_OBJ_DIRTY   = 0x45,
    OFF_OBJ_IDX     = 0x4c,
    OFF_ORBIT_A     = 0x00,
    OFF_ORBIT_B     = 0x02,
    OFF_ORBIT_C     = 0x04,
    OFF_ORBIT_DIST  = 0x08,
    OFF_ORBIT_SPEED = 0x0c,
    ORBIT_STRIDE    = 16
};

static s32 FX_MUL(s32 a, s32 b) {
    s64 t = 0x800;
    t += (s64) a * b;
    return (s32) (t >> 12);
}

/* Signed halfword sine/cosine table (4-byte { sin, cos } entries), indexed by (angle >> 4). */
static s16 SinIdx(s32 idx) {
    return DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) ((idx >> 4) << 2));
}

static s16 CosIdx(s32 idx) {
    return DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) (((idx >> 4) << 2) + 2));
}

void func_020bfc4c(ds_ptr ctl_va, ds_ptr obj_va, s32 scale) {
    ds_ptr o = DS_ADDR(data_0210ecf4) +
               (u32) DS_FIELD_R(s32, obj_va, OFF_OBJ_IDX) * ORBIT_STRIDE;
    ds_ptr pos = obj_va + (u32) OFF_OBJ_POS;
    ds_ptr mark = ds_stack_mark();
    ds_ptr v = ds_stack_alloc(12u);
    s32 ang = DS_FIELD_R(u16, o, OFF_ORBIT_A);
    s32 b = DS_FIELD_R(u16, o, OFF_ORBIT_B);
    s32 g = DS_FIELD_R(u16, o, OFF_ORBIT_C);
    s32 dist = DS_FIELD_R(s32, o, OFF_ORBIT_DIST);
    s32 speed = DS_FIELD_R(s32, o, OFF_ORBIT_SPEED);
    s32 x = 0;
    s32 y = FX_MUL(dist, 0x1000);
    s32 z = 0;
    s32 t, s, c;

    s = SinIdx(ang);
    c = CosIdx(ang);
    t = FX_MUL(x, c) - FX_MUL(y, s);
    y = FX_MUL(y, c) + FX_MUL(x, s);
    x = t;
    s = SinIdx(b);
    c = CosIdx(b);
    t = FX_MUL(y, c) - FX_MUL(z, s);
    z = FX_MUL(z, c) + FX_MUL(y, s);
    y = t;
    s = SinIdx(g);
    c = CosIdx(g);
    t = FX_MUL(x, c) + FX_MUL(z, s);
    z = FX_MUL(z, c) - FX_MUL(x, s);
    x = t;

    DS_FIELD_W(u16, o, OFF_ORBIT_A,
               (u16) (ang + FX_MUL(DS_FIELD_R(u16, ctl_va, OFF_CTL_RATE), scale)));
    DS_FIELD_W(s32, o, OFF_ORBIT_DIST, dist + FX_MUL(speed, scale));

    DS_FIELD_W(s32, v, 0, DS_FIELD_R(s32, pos, 0) + FX_MUL(x, scale));
    DS_FIELD_W(s32, v, 4, DS_FIELD_R(s32, pos, 4) + FX_MUL(y, scale));
    DS_FIELD_W(s32, v, 8, DS_FIELD_R(s32, pos, 8) + FX_MUL(z, scale));
    if (DS_FIELD_R(s32, pos, 0) != DS_FIELD_R(s32, v, 0) ||
        DS_FIELD_R(s32, pos, 4) != DS_FIELD_R(s32, v, 4) ||
        DS_FIELD_R(s32, pos, 8) != DS_FIELD_R(s32, v, 8)) {
        DS_FIELD_W(s32, pos, 0, DS_FIELD_R(s32, v, 0));
        DS_FIELD_W(s32, pos, 4, DS_FIELD_R(s32, v, 4));
        DS_FIELD_W(s32, pos, 8, DS_FIELD_R(s32, v, 8));
        DS_FIELD_W(u8, obj_va, OFF_OBJ_DIRTY, 1);
    }
    ds_stack_restore(mark);
}
