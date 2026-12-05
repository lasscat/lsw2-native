/* Converted from lsw2-cpp (func_0200940c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec;

typedef struct {
    s32 v;} Fx;

typedef struct {
    s32 unk0;
    Vec pos;
    u8 pad10[0x20];
    s32 radius;} Obj;

enum {
    REG_DIVCNT_ADDR      = 0x04000280,
    REG_DIV_NUMER_ADDR   = 0x04000290,
    REG_DIV_DENOM_ADDR   = 0x04000298,
    REG_DIV_RESULT_ADDR  = 0x040002A0,
    REG_SQRTCNT_ADDR     = 0x040002B0,
    REG_SQRT_RESULT_ADDR = 0x040002B4,
    REG_SQRT_PARAM_ADDR  = 0x040002B8,
    DIV_MODE_64_64       = 2,
    SQRT_MODE_64         = 1,
    HW_BUSY              = 0x8000,
    FX32_ONE             = 0x1000,
    FX32_HALF            = 0x800,
};

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + FX32_HALF) >> 12);
}

/*
 * Intersects a ray with a sphere and returns the unit outward normal at the
 * hit point (3D counterpart of func_0200913c).
 *
 * The direction is normalised with the inlined hardware sqrt/divide sequence
 * (falling back to DS_GLOBAL(Vec, data_020ff9b4) when it is zero). With d = centre - origin,
 * b = 2(dir.d) and c = |d|^2 - r^2 are passed to func_0200a34c, which returns
 * the hit distance. The hit point minus the centre, divided by the radius
 * (fx32), is written to out; the z result is stored into out->x, so out->z
 * stays 0.
 */
void func_0200940c(ds_ptr out_va, ds_ptr origin_va, ds_vec3 dir, ds_ptr sphere_va) {
    Vec *out = (out_va != 0u) ? DS_PTR(Vec, out_va) : NULL;
    Vec *origin = (origin_va != 0u) ? DS_PTR(Vec, origin_va) : NULL;
    Obj *sphere = (sphere_va != 0u) ? DS_PTR(Obj, sphere_va) : NULL;
    s64 lenSq;
    s32 sqrtLen;
    s64 recip;
    u32 divLo;
    u32 divHi;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 bv;
    s32 cv;
    s32 distSqXY;
    Fx b;
    Fx c;
    s32 hitX;
    s32 hitY;
    s32 hitZ;
    s32 invRadius;
    ds_ptr distMark;
    ds_ptr distVa;
    s32 *dist;

    if ((dir.x == 0) && (dir.y == 0) && (dir.z == 0)) {
        if (ds_host_to_va(&dir) != DS_ADDR(data_020ff9b4)) {
            dir.x = DS_GLOBAL(Vec, data_020ff9b4).x;
            dir.y = DS_GLOBAL(Vec, data_020ff9b4).y;
            dir.z = DS_GLOBAL(Vec, data_020ff9b4).z;
        }
    } else {
        lenSq = (s64) dir.x * dir.x;
        lenSq += (s64) dir.y * dir.y;
        lenSq += (s64) dir.z * dir.z;

        /* DIV: W16 DIVCNT=64bit mode, then low/high 32-bit numerator/denominator. */
        DS_MMIO_W16(REG_DIVCNT_ADDR, DIV_MODE_64_64);
        DS_MMIO_W32(REG_DIV_NUMER_ADDR, 0);
        DS_MMIO_W32(REG_DIV_NUMER_ADDR + 4, 0x01000000u);
        DS_MMIO_W32(REG_DIV_DENOM_ADDR, (u32) lenSq);
        DS_MMIO_W32(REG_DIV_DENOM_ADDR + 4, (u32) ((u64) lenSq >> 32));

        /* SQRT: W16 SQRTCNT=64bit mode, then low/high 32-bit parameter. */
        DS_MMIO_W16(REG_SQRTCNT_ADDR, SQRT_MODE_64);
        DS_MMIO_W32(REG_SQRT_PARAM_ADDR, (u32) ((u64) lenSq << 2));
        DS_MMIO_W32(REG_SQRT_PARAM_ADDR + 4, (u32) (((u64) lenSq << 2) >> 32));

        while ((DS_MMIO_R16(REG_SQRTCNT_ADDR) & HW_BUSY) != 0) {
        }
        sqrtLen = (s32) DS_MMIO_R32(REG_SQRT_RESULT_ADDR);

        while ((DS_MMIO_R16(REG_DIVCNT_ADDR) & HW_BUSY) != 0) {
        }
        divLo = DS_MMIO_R32(REG_DIV_RESULT_ADDR);
        divHi = DS_MMIO_R32(REG_DIV_RESULT_ADDR + 4);
        recip = (s64) (((u64) divHi << 32) | divLo);

        recip *= sqrtLen;

        dir.x = (s32) ((recip * dir.x + (1LL << 44)) >> 45);
        dir.y = (s32) ((recip * dir.y + (1LL << 44)) >> 45);
        dir.z = (s32) ((recip * dir.z + (1LL << 44)) >> 45);
    }

    dz = sphere->pos.z;
    dz -= origin->z;
    dy = sphere->pos.y;
    dy -= origin->y;
    dx = sphere->pos.x;
    dx -= origin->x;
    bv = fx_mul(dir.x, dx) + fx_mul(dir.y, dy);
    bv += fx_mul(dir.z, dz);
    bv *= 2;
    distSqXY = fx_mul(dx, dx) + fx_mul(dy, dy);
    cv       = distSqXY + fx_mul(dz, dz) - fx_mul(sphere->radius, sphere->radius);
    b.v      = bv;
    c.v      = cv;

    distMark = ds_stack_mark();
    distVa = ds_stack_alloc((u32) sizeof(s32));
    dist = DS_PTR(s32, distVa);
    func_0200a34c(distVa, b.v, c.v);

    hitX      = origin->x + fx_mul(*dist, dir.x);
    hitY      = origin->y + fx_mul(*dist, dir.y);
    hitZ      = origin->z + fx_mul(*dist, dir.z);
    invRadius = FX_Div(FX32_ONE, sphere->radius);

    out->x = 0;
    out->y = 0;
    out->z = 0;
    hitX -= sphere->pos.x;
    out->x = fx_mul(hitX, invRadius);
    hitY -= sphere->pos.y;
    out->y = fx_mul(hitY, invRadius);
    hitZ -= sphere->pos.z;
    out->x = fx_mul(hitZ, invRadius);

    ds_stack_restore(distMark);
}
