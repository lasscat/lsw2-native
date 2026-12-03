/* Converted from lsw2-cpp (func_02095548) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

class Fixed {
public:
    s32 v;
    operator s32() const {
        return v;
    }
};
inline s32 operator*(s32 a, const Fixed &b) {
    return (s32) (((s64) a * (s32) b + 0x800) >> 12);
}

class Vec3 {
public:
    s32 x;
    s32 y;
    s32 z;
    Vec3 &Scale(Fixed sx, Fixed sy, Fixed sz) {
        x = x * sx;
        y = y * sy;
        z = z * sz;
        return *this;
    }
    Vec3 &operator*=(Fixed s) {
        return Scale(s, s, s);
    }
    Vec3 &operator+=(const Vec3 &o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

class Particle {
public:
    Vec3 pos;
};
class Emitter;

typedef struct {
    u8 pad[0x28];
    Vec3 pos;} Camera;

typedef struct {
    s32 m[4][4];} MtxFx44;
typedef struct {
    s32 m[4][3];} MtxFx43;
typedef struct {
    s32 m[3][3];} MtxFx33;

/* DS_GLOBAL(Glb, NNS_G3dGlb) (DTCM 0x027e0c14). Member offsets come from other functions:
 * projMtx = data_027e0c1c and cameraMtx = data_027e0c60 (func_02019c18), lightVec and
 * lightColor (func_0208fbd8), rot = data_027e0cd0, trans = data_027e0cf4 (func_020c42dc),
 * scale = data_027e0d00 (func_020c4304), and camPos/camUp/camTarget at 0x240-0x263
 * (func_02019c18). The full size matters: if the type is declared only 0x100 bytes long,
 * mwcc no longer keeps the trans/flag stores apart from the loads and stores of the stack
 * vectors, and the stores are scheduled in source order. */
typedef struct {
    u32 unk00;          /* 0x00 */
    u32 unk04;          /* 0x04 */
    MtxFx44 projMtx;    /* 0x08 */
    u32 unk48;          /* 0x48 */
    MtxFx43 cameraMtx;  /* 0x4c */
    u32 unk7c;          /* 0x7c */
    u32 lightVec[4];    /* 0x80 */
    u32 unk90[6];       /* 0x90 */
    u32 lightColor[4];  /* 0xa8 */
    u32 unkB8;          /* 0xb8 */
    MtxFx33 rot;        /* 0xbc */
    Vec3 trans;         /* 0xe0 */
    Vec3 scale;         /* 0xec */
    u32 unkF8;          /* 0xf8 */
    u32 flag;           /* 0xfc */
    u8 pad100[0x240 - 0x100];
    Vec3 camPos;        /* 0x240 */
    Vec3 camUp;         /* 0x24c */
    Vec3 camTarget;     /* 0x258 */} Glb;

enum {
    /* DS_GLOBAL(Glb, NNS_G3dGlb).flag bits cleared when the base transform changes (as in func_020c42dc). */
    GLB_FLAGS_BASE_CHANGED = 0xa4,
    /* Screen pixel the view ray is cast through. */
    SCREEN_X = 0x34,
    SCREEN_Y = 8,
};

/* Sets the global base translation and marks the derived matrices stale. */
static inline void glb_set_base_trans(const Vec3 *v) {
    DS_GLOBAL(Glb, NNS_G3dGlb).trans = *v;
    DS_GLOBAL(Glb, NNS_G3dGlb).flag &= ~GLB_FLAGS_BASE_CHANGED;
}

static inline void glb_set_base_trans_v(Vec3 v) {
    glb_set_base_trans(&v);
}

static inline void vec_sub(const Vec3 *a, const Vec3 *b, Vec3 *d) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_normalize(const Vec3 *src, Vec3 *dst) {
    s64 t = (s64) src->x * src->x;
    s32 sqrt;
    s64 div;

    t += (s64) src->y * src->y;
    t += (s64) src->z * src->z;

    DS_MMIO_W16(0x04000280u, 2);
    DS_MMIO_W64(0x04000290u, 1LL << 56);
    DS_MMIO_W64(0x04000298u, t);

    DS_MMIO_W16(0x040002B0u, 1);
    DS_MMIO_W64(0x040002B8u, t << 2);

    while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
    }
    sqrt = (s32) DS_MMIO_R32(0x040002B4u);

    while (DS_MMIO_R16(0x04000280u) & 0x8000) {
    }
    div = (s64) DS_MMIO_R64(0x040002A0u);

    div *= sqrt;

    dst->x = (s32) ((div * src->x + (1LL << 44)) >> 45);
    dst->y = (s32) ((div * src->y + (1LL << 44)) >> 45);
    dst->z = (s32) ((div * src->z + (1LL << 44)) >> 45);
}

static inline s32 vec_distance(const Vec3 *a, const Vec3 *b) {
    s64 t;
    s32 dx = a->x - b->x;
    s32 dy = a->y - b->y;
    s32 dz = a->z - b->z;
    t = (s64) dx * dx + (s64) dy * dy;
    t += (s64) dz * dz;
    t <<= 2;

    DS_MMIO_W16(0x040002B0u, 1);
    DS_MMIO_W64(0x040002B8u, t);

    while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
    }
    return ((s32) DS_MMIO_R32(0x040002B4u) + 1) >> 1;
}

/* Returns (through out, the caller's Vec3 return slot) a point on the world-space ray through
 * screen pixel (SCREEN_X, SCREEN_Y). The base translation is set to the particle position
 * first. The ray direction far - near is normalized with the hardware DIV/SQRT units; if it
 * is zero, data_020ff9b4 is used instead. The direction is scaled by the distance from the
 * particle to the camera position (func_020aaea8()->pos) and added to the near point.
 * func_020953b0 moves its particles toward this point. */
void func_02095548(ds_ptr out_va, ds_ptr emitter, ds_ptr p_va) {
    Vec3 *out = (out_va != 0u) ? DS_PTR(Vec3, out_va) : NULL;
    Particle *p = (p_va != 0u) ? DS_PTR(Particle, p_va) : NULL;
    Vec3 near;
    Vec3 far;
    Vec3 pos;

    glb_set_base_trans_v(p->pos);
    near.x = 0;
    near.y = 0;
    near.z = 0;
    far.x = 0;
    far.y = 0;
    far.z = 0;
    NNS_G3dScrPosToWorldLine(SCREEN_X, SCREEN_Y, &near, &far);
    vec_sub(&far, &near, out);
    if (out->x == 0 && out->y == 0 && out->z == 0) {
        vec_set(out, DS_ADDR(data_020ff9b4));
    } else {
        vec_normalize(out, out);
    }
    Fixed dist;
    dist.v = vec_distance(&p->pos, &func_020aaea8()->pos);
    *out *= dist;
    *out += near;
}
