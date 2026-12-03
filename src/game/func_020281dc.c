/* Converted from lsw2-cpp (func_020281dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct H {
    u16 v;} H;

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
typedef struct Entity {
    ds_ptr vtable;
    u8 pad04[0x3c];
    u8 f40;
    u8 pad41[0x1f];
    Vec3 vel;
    u8 pad6c[0x44];
    Vec3 pos;
    u8 padbc[0xe];
    H angle;
    u8 padcc[0x82];
    u16 b0 : 1;
    u16 b1 : 1;
    u16 rest : 14;} Entity;

void func_020281dc(ds_ptr arg0, ds_ptr arg1) {
    Vec3 out;
    Vec3 vec;
    s64 t;
    s32 sq;
    s32 q;

    if (arg0 == NULL || arg1 == NULL) {
        return;
    }

    func_0202915c(arg0, arg1);

    if (arg1->f40 != 0) {
        DS_VCALL(arg1, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), arg1, 43, 0, 1, 0);
        func_02029468(arg1);
        return;
    }

    s32 dx = arg0->pos.x - arg1->pos.x;
    s32 dy = arg0->pos.y - arg1->pos.y;
    s32 dz = arg0->pos.z - arg1->pos.z;
    t      = (s64) dz * dz;
    t += (s64) dx * dx + (s64) dy * dy;

    DS_MMIO_W16(0x040002b0u, 1);
    DS_MMIO_W64(0x040002b8u, t << 2);
    while (DS_MMIO_R16(0x040002b0u) & 0x8000) {
    }
    sq = (s32) DS_MMIO_R32(0x040002b4u);

    q = FX_Div(0x1000, ((sq + 1) >> 1) + 0x1000);

    vec.x = 0;
    vec.y = (s32) (((s64) q * 0x1800 + 0x800) >> 12);
    vec.z = (s32) ((((s64) q << 12) + 0x800) >> 12);

    func_02028fb0(&out, &vec, arg0->angle);

    arg1->vel.x += out.x;
    arg1->vel.y += out.y;
    arg1->vel.z += out.z;

    if (arg1->b1 == 1) {
        DS_VCALL(arg1, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), arg1, 42, 0, 1, 0);
    }
}
