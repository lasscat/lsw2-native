/* Converted from lsw2-cpp (func_020bdb40) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} V3;

typedef struct {
    u16 v;} Ang;

/* Binary angle units: 0x10000 is a full turn; the top 12 bits index the
 * interleaved {sin, cos} table (20.12 fixed point). */
enum {
    HALF_TURN = 0x8000,
    FULL_TURN = 0xFFFF
};

static inline void setang(Ang *p, s32 lo, s32 hi) {
    p->v = func_02062ab4(lo, hi);
}

static inline void rotX(V3 *v, Ang ang) {
    s32 s, c, y, z, ny, t;
    int i;
    i = ang.v >> 4;
    i *= 2;
    s  = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) i * 2u);
    c  = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) (i + 1) * 2u);
    y  = v->y;
    z  = v->z;
    t  = (s32) (((s64) z * s + 0x800) >> 12);
    ny = (s32) (((s64) y * c + 0x800) >> 12);
    ny -= t;
    v->y = ny;
    v->z = (s32) (((s64) y * s + 0x800) >> 12);
    t    = (s32) (((s64) z * c + 0x800) >> 12);
    t += v->z;
    v->z = t;
}

static inline void rotY(V3 *v, Ang ang) {
    s32 s, c, x, z, nx, t;
    int i;
    i = ang.v >> 4;
    i *= 2;
    s  = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) i * 2u);
    c  = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) (i + 1) * 2u);
    x  = v->x;
    z  = v->z;
    t  = (s32) (((s64) z * s + 0x800) >> 12);
    nx = (s32) (((s64) x * c + 0x800) >> 12);
    nx += t;
    v->x = nx;
    v->z = (s32) (((s64) x * s + 0x800) >> 12);
    t    = (s32) (((s64) z * c + 0x800) >> 12);
    t -= v->z;
    v->z = t;
}

static inline void rotB(V3 *v, Ang a, Ang *pb) {
    setang(pb, 0, FULL_TURN);
    {
        Ang bv = *pb;
        rotX(v, a);
        rotY(v, bv);
    }
}

/*
 * Virtual slot 0x04 of the table at data_02101190 (slot 0x08 is func_020bdcfc,
 * which fills spec + 0x68 / + 0x6c). Writes a vector to out: DS_ADDR(data_020ff9b4)
 * with y replaced by a random value in [spec + 0x68, spec + 0x6c]
 * (func_02062ab4 returns a random integer in [lo, hi]), rotated about X by a
 * random angle in [0, HALF_TURN] and then about Y by a random angle in
 * [0, FULL_TURN].
 */
void func_020bdb40(ds_ptr out_va, ds_ptr spec) {
    V3 *out = (out_va != 0u) ? DS_PTR(V3, out_va) : NULL;
    Ang a, b;
    out->x = DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0u);
    out->y = DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4u);
    out->z = DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8u);
    out->y = func_02062ab4(DS_FIELD_R(s32, spec, 0x68), DS_FIELD_R(s32, spec, 0x6C));
    setang(&a, 0, HALF_TURN);
    rotB(out, a, &b);
}
