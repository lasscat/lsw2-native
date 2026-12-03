/* Converted from lsw2-cpp (func_02006e88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 sc;
    Vec3 v;} Out;

void func_02006e88(ds_ptr arg0, ds_ptr arg1) {
    Vec3 v;
    Out out;
    s32 q[4];
    s64 t;
    s32 sqrt;
    s64 div;
    s32 r;
    s32 dz;
    s32 dx;
    s32 a8;
    s32 b8;
    s32 a0;
    s32 b0;

    if (arg1 == 0) {
        return;
    }

    a8  = DS_FIELD_R(s32, arg1, 0xb8);
    b8  = DS_FIELD_R(s32, arg0, 0xb8);
    a0  = DS_FIELD_R(s32, arg1, 0xb0);
    b0  = DS_FIELD_R(s32, arg0, 0xb0);
    dz  = a8 - b8;
    dx  = a0 - b0;
    v.x = dx;
    v.z = dz;
    v.y = 0;

    r = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg1, 0x20), 0x30);
    if (a8 >= b8 + r || a8 <= b8 - r) {
        v.x = 0;
    } else {
        v.z = 0;
    }

    if (v.x == 0 && v.y == 0 && v.z == 0) {
        if (&v != DS_ADDR(data_020ff9b4)) {
            v.x = DS_GLOBAL(Vec3, data_020ff9b4).x;
            v.y = DS_GLOBAL(Vec3, data_020ff9b4).y;
            v.z = DS_GLOBAL(Vec3, data_020ff9b4).z;
        }
    } else {
        t = (s64) DS_FIELD_R(s32, &v, 0) * DS_FIELD_R(s32, &v, 0);
        t += (s64) DS_FIELD_R(s32, &v, 4) * DS_FIELD_R(s32, &v, 4);
        t += (s64) DS_FIELD_R(s32, &v, 8) * DS_FIELD_R(s32, &v, 8);

        DS_MMIO_W16(0x04000280u, 2);
        DS_MMIO_W64(0x04000290u, 1LL << 56);
        DS_MMIO_W64(0x04000298u, t);

        DS_MMIO_W16(0x040002b0u, 1);
        DS_MMIO_W64(0x040002b8u, t << 2);

        while (DS_MMIO_R16(0x040002b0u) & 0x8000) {
        }
        sqrt = (s32) DS_MMIO_R32(0x040002b4u);

        while (DS_MMIO_R16(0x04000280u) & 0x8000) {
        }
        div = (s64) DS_MMIO_R64(0x040002a0u);

        div *= sqrt;

        v.x = (s32) ((div * v.x + (1LL << 44)) >> 45);
        v.y = (s32) ((div * v.y + (1LL << 44)) >> 45);
        v.z = (s32) ((div * v.z + (1LL << 44)) >> 45);
    }

    out.v.x = v.x;
    out.v.y = v.y;
    out.v.z = v.z;

    func_02007f24(&out.sc, 0, 1.875f);

    DS_FIELD_W(s32, q, 0, out.sc);
    DS_FIELD_W(s32, q, 4, out.sc);
    out.v.x                 = (s32) (((s64) out.v.x * out.sc + 0x800) >> 12);
    DS_FIELD_W(s32, q, 8, out.sc);
    out.v.y                 = (s32) (((s64) out.v.y * out.sc + 0x800) >> 12);
    DS_FIELD_W(s32, q, 12, out.sc);
    out.v.z                 = (s32) (((s64) out.v.z * out.sc + 0x800) >> 12);

    if (&DS_FIELD_R(Vec3, arg1, 0x60) != &out.v) {
        DS_FIELD_R(Vec3, arg1, 0x60).x = out.v.x;
        DS_FIELD_R(Vec3, arg1, 0x60).y = out.v.y;
        DS_FIELD_R(Vec3, arg1, 0x60).z = out.v.z;
    }
    DS_FIELD_R(u32, arg1, 8) &= ~0x200;
    if (&DS_FIELD_R(Vec3, arg0, 0x60) != &out.v) {
        DS_FIELD_R(Vec3, arg0, 0x60).x = out.v.x;
        DS_FIELD_R(Vec3, arg0, 0x60).y = out.v.y;
        DS_FIELD_R(Vec3, arg0, 0x60).z = out.v.z;
    }
    DS_FIELD_R(u32, arg0, 8) &= ~0x200;
}
