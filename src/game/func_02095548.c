/* Converted from lsw2-cpp (func_02095548) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;
} Fixed;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    Vec3 pos;
} Particle;

typedef struct {
    u8 pad[0x28];
    Vec3 pos;
} Camera;

typedef struct {
    s32 m[4][4];
} MtxFx44;
typedef struct {
    s32 m[4][3];
} MtxFx43;
typedef struct {
    s32 m[3][3];
} MtxFx33;

/* DS_GLOBAL(Glb, NNS_G3dGlb) (DTCM 0x027e0c14). Member offsets come from other functions:
 * projMtx = data_027e0c1c and cameraMtx = data_027e0c60 (func_02019c18), lightVec and
 * lightColor (func_0208fbd8), rot = data_027e0cd0, trans = data_027e0cf4 (func_020c42dc),
 * scale = data_027e0d00 (func_020c4304), and camPos/camUp/camTarget at 0x240-0x263
 * (func_02019c18). */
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
    Vec3 camTarget;     /* 0x258 */
} Glb;

enum {
    /* DS_GLOBAL(Glb, NNS_G3dGlb).flag bits cleared when the base transform changes (as in func_020c42dc). */
    GLB_FLAGS_BASE_CHANGED = 0xa4,
    /* Screen pixel the view ray is cast through. */
    SCREEN_X = 0x34,
    SCREEN_Y = 8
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
    s64 t = (s64) src->y * src->y;
    u64 q;
    s32 sqrt;
    u32 lo;
    u32 hi;
    s64 div;

    t += (s64) src->x * src->x;
    t += (s64) src->z * src->z;
    q = (u64) t << 2;

    DS_MMIO_W16(0x04000280u, 2u);
    DS_MMIO_W32(0x04000290u, 0u);
    DS_MMIO_W32(0x04000294u, 0x01000000u);
    DS_MMIO_W32(0x04000298u, (u32) (u64) t);
    DS_MMIO_W32(0x0400029Cu, (u32) ((u64) t >> 32));

    DS_MMIO_W16(0x040002B0u, 1u);
    DS_MMIO_W32(0x040002B8u, (u32) q);
    DS_MMIO_W32(0x040002BCu, (u32) (q >> 32));

    while (DS_MMIO_R16(0x040002B0u) & 0x8000u) {
    }
    sqrt = (s32) DS_MMIO_R32(0x040002B4u);

    while (DS_MMIO_R16(0x04000280u) & 0x8000u) {
    }
    lo = DS_MMIO_R32(0x040002A0u);
    hi = DS_MMIO_R32(0x040002A4u);
    div = (s64) (((u64) hi << 32) | (u64) lo);

    div *= (s64) sqrt;

    dst->x = (s32) ((div * src->x + ((s64) 1 << 44)) >> 45);
    dst->y = (s32) ((div * src->y + ((s64) 1 << 44)) >> 45);
    dst->z = (s32) ((div * src->z + ((s64) 1 << 44)) >> 45);
}

static inline s32 vec_distance(const Vec3 *a, const Vec3 *b) {
    s64 t;
    u64 q;
    s32 dx = a->x - b->x;
    s32 dy = a->y - b->y;
    s32 dz = a->z - b->z;
    t = (s64) dy * dy + (s64) dx * dx;
    t += (s64) dz * dz;
    q = (u64) t << 2;

    DS_MMIO_W16(0x040002B0u, 1u);
    DS_MMIO_W32(0x040002B8u, (u32) q);
    DS_MMIO_W32(0x040002BCu, (u32) (q >> 32));

    while (DS_MMIO_R16(0x040002B0u) & 0x8000u) {
    }
    return (s32) (DS_MMIO_R32(0x040002B4u) + 1u) >> 1;
}

/* Returns (through out, the caller's Vec3 return slot) a point on the world-space ray through
 * screen pixel (SCREEN_X, SCREEN_Y). The base translation is set to the particle position
 * first. The ray direction far - near is normalized with the hardware DIV/SQRT units; if it
 * is zero, data_020ff9b4 is used instead. The direction is scaled by the distance from the
 * particle to the camera position (func_020aaea8()->pos) and added to the near point.
 * func_020953b0 moves its particles toward this point. */
void func_02095548(ds_ptr out_va, ds_ptr emitter, ds_ptr p_va) {
    ds_ptr mark;
    ds_ptr near_va;
    ds_ptr far_va;
    Vec3 *out = (out_va != 0u) ? DS_PTR(Vec3, out_va) : NULL;
    Particle *p = (p_va != 0u) ? DS_PTR(Particle, p_va) : NULL;
    Vec3 *near;
    Vec3 *far;
    Fixed dist;

    DS_UNUSED(emitter);
    /* ARM passes sp+16 (near) and sp+40 (far) as DS addresses. */
    mark   = ds_stack_mark();
    near_va = ds_stack_alloc((u32) sizeof(Vec3));
    far_va  = ds_stack_alloc((u32) sizeof(Vec3));
    near   = DS_PTR(Vec3, near_va);
    far    = DS_PTR(Vec3, far_va);

    glb_set_base_trans_v(p->pos);
    near->x = 0;
    near->y = 0;
    near->z = 0;
    far->x = 0;
    far->y = 0;
    far->z = 0;
    NNS_G3dScrPosToWorldLine(SCREEN_X, SCREEN_Y, near_va, far_va);
    vec_sub(far, near, out);
    if (out->x == 0 && out->y == 0 && out->z == 0) {
        vec_set(out, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
    } else {
        vec_normalize(out, out);
    }
    dist.v = vec_distance(&p->pos, &DS_PTR(Camera, func_020aaea8())->pos);
    out->x = (s32) (((s64) out->x * dist.v + 0x800) >> 12);
    out->y = (s32) (((s64) out->y * dist.v + 0x800) >> 12);
    out->z = (s32) (((s64) out->z * dist.v + 0x800) >> 12);
    out->x += near->x;
    out->y += near->y;
    out->z += near->z;
    ds_stack_restore(mark);
}
