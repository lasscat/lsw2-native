/* Converted from lsw2-cpp (func_020613e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u8 pad0[0x494];
    s32 speed;
    u16 rot[3];
    u8 pad49e[2];
    Vec3 dir;
    u8 randomize;
    u8 pad4ad[3];
    Vec3 color;
    u8 phase;
} Obj;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline Vec3 *vec_init(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = (s32)((u32)x << 12);
    v->y = (s32)((u32)y << 12);
    v->z = (s32)((u32)z << 12);
    return v;
}

static inline void vec_normalize(const Vec3 *src, Vec3 *dst) {
    s64 t;
    u64 t2;
    s64 div;
    s32 sqrt_val;
    u64 div_lo;
    u64 div_hi;

    t = (s64)src->x * src->x;
    t += (s64)src->y * src->y;
    t += (s64)src->z * src->z;

    DS_MMIO_W16(0x04000280u, 2u);
    DS_MMIO_W32(0x04000290u, 0u);
    DS_MMIO_W32(0x04000294u, 0x01000000u);
    DS_MMIO_W32(0x04000298u, (u32)(u64)t);
    DS_MMIO_W32(0x0400029Cu, (u32)((u64)t >> 32));

    t2 = (u64)t << 2;
    DS_MMIO_W16(0x040002B0u, 1u);
    DS_MMIO_W32(0x040002B8u, (u32)t2);
    DS_MMIO_W32(0x040002BCu, (u32)(t2 >> 32));

    while (DS_MMIO_R16(0x040002B0u) & 0x8000u) {
    }
    sqrt_val = (s32)DS_MMIO_R32(0x040002B4u);

    while (DS_MMIO_R16(0x04000280u) & 0x8000u) {
    }
    div_lo = (u64)DS_MMIO_R32(0x040002A0u);
    div_hi = (u64)DS_MMIO_R32(0x040002A4u);
    div    = (s64)((div_hi << 32) | div_lo);
    div *= sqrt_val;

    dst->x = (s32)((div * src->x + (1LL << 44)) >> 45);
    dst->y = (s32)((div * src->y + (1LL << 44)) >> 45);
    dst->z = (s32)((div * src->z + (1LL << 44)) >> 45);
}

void func_020613e8(ds_ptr obj_va) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    ds_ptr cfg_va;
    ds_ptr fx_mark;
    ds_ptr fx_va;
    Vec3 v;
    s32 t;

    if (obj->randomize) {
        s32 rz = func_02062ab4(-100, 100);
        s32 ry = func_02062ab4(-100, 100);
        s32 rx = func_02062ab4(-100, 100);
        vec_set(&obj->dir, vec_init(&v, rx, ry, rz));
        obj->randomize = 0;
    }

    cfg_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210daf4), 8);
    if (cfg_va != 0u) {
        if (DS_FIELD_R(u16, cfg_va, 0x1e) == 0) {
            vec_set(&obj->color, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
            obj->phase = 0;
        }
        obj->speed = FX_Div(0x3c000, FX_Div(0x1f000, FX_Div(DS_FIELD_R(u8, cfg_va, 0x2b) << 12, 0x3c000)));
        if (obj->speed >= 0x1f000) {
            fx_mark = ds_stack_mark();
            fx_va   = ds_stack_alloc((u32)sizeof(s32));
            func_02007f24(fx_va, 30.99);
            obj->speed = DS_FIELD_R(s32, fx_va, 0);
            ds_stack_restore(fx_mark);
        }
    } else {
        obj->speed = 0x1000;
    }

    switch (obj->phase) {
        case 0:
        default:
            obj->color.x += obj->speed;
            if (obj->color.x >= 0x1f000) {
                obj->color.x = 0x1f000 - (s32)(obj->color.x - 0x1f000);
                obj->phase++;
            }
            break;
        case 1:
            obj->color.x -= obj->speed;
            if (obj->color.x <= 0) {
                obj->color.x = -obj->color.x;
                obj->phase++;
            }
            break;
        case 2:
            obj->color.y += obj->speed;
            if (obj->color.y >= 0x1f000) {
                obj->color.y = 0x1f000 - (s32)(obj->color.y - 0x1f000);
                obj->phase++;
            }
            break;
        case 3:
            obj->color.y -= obj->speed;
            if (obj->color.y <= 0) {
                obj->color.y = -obj->color.y;
                obj->phase++;
            }
            break;
        case 4:
            obj->color.z += obj->speed;
            if (obj->color.z >= 0x1f000) {
                obj->color.z = 0x1f000 - (s32)(obj->color.z - 0x1f000);
                obj->phase++;
            }
            break;
        case 5:
            obj->color.z -= obj->speed;
            if (obj->color.z <= 0) {
                obj->color.z = -obj->color.z;
                obj->phase++;
            }
            break;
        case 6:
            obj->color.z += obj->speed;
            obj->color.x += obj->speed;
            obj->color.y += obj->speed;
            if (obj->color.z >= 0x1f000) {
                obj->color.z = 0x1f000 - (s32)(obj->color.z - 0x1f000);
                obj->color.x = 0x1f000 - (s32)(obj->color.x - 0x1f000);
                obj->color.y = 0x1f000 - (s32)(obj->color.y - 0x1f000);
                obj->phase++;
            }
            break;
        case 7:
            obj->color.z -= obj->speed;
            obj->color.x -= obj->speed;
            obj->color.y -= obj->speed;
            if (obj->color.z <= 0) {
                obj->color.z = -obj->color.z;
                obj->color.x = -obj->color.x;
                obj->color.y = -obj->color.y;
                obj->phase   = 0;
            }
            break;
    }

    /* Rotate dir about X, Y, then Z by rot[0..2]. DS_ADDR(data_020f88c4) holds Q12
     * (sin, cos) pairs indexed by angle >> 4. */
    {
        s32 s;
        s32 c;
        s32 y;
        s32 z;
        s32 ny;
        s32 nz;

        s          = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)((obj->rot[0] >> 4) << 2));
        c          = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(((obj->rot[0] >> 4) * 2 + 1) * 2));
        y          = obj->dir.y;
        z          = obj->dir.z;
        ny         = (s32)(((s64)z * s + 0x800) >> 12);
        ny         = (s32)(((s64)y * c + 0x800) >> 12) - ny;
        t          = (s32)(((s64)y * s + 0x800) >> 12);
        nz         = (s32)(((s64)z * c + 0x800) >> 12);
        obj->dir.y = ny;
        obj->dir.z = nz + t;
    }
    {
        s32 s;
        s32 c;
        s32 x;
        s32 z;
        s32 nx;

        s          = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)((obj->rot[1] >> 4) << 2));
        c          = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(((obj->rot[1] >> 4) * 2 + 1) * 2));
        x          = obj->dir.x;
        z          = obj->dir.z;
        t          = (s32)(((s64)z * s + 0x800) >> 12);
        nx         = (s32)(((s64)x * c + 0x800) >> 12);
        obj->dir.x = nx + t;
        t          = (s32)(((s64)x * s + 0x800) >> 12);
        t          = (s32)(((s64)z * c + 0x800) >> 12) - t;
        obj->dir.z = t;
    }
    {
        s32 s;
        s32 c;
        s32 x;
        s32 y;
        s32 nx;
        s32 ny;
        s64 q;

        s  = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)((obj->rot[2] >> 4) << 2));
        c  = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(((obj->rot[2] >> 4) * 2 + 1) * 2));
        x  = obj->dir.x;
        y  = obj->dir.y;
        nx = (s32)(((s64)y * s + 0x800) >> 12);
        nx = (s32)(((s64)x * c + 0x800) >> 12) - nx;
        q  = (s64)x * s;
        q  = (q + 0x800) >> 12;
        ny = (s32)(((s64)y * c + 0x800) >> 12);
        ny += (s32)q;
        obj->dir.x = nx;
        obj->dir.y = ny;
    }

    if (obj->dir.x == 0 && obj->dir.y == 0 && obj->dir.z == 0) {
        vec_set(&obj->dir, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
    } else {
        vec_normalize(&obj->dir, &obj->dir);
    }
}
