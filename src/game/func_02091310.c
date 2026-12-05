/* Converted from lsw2-cpp (func_02091310) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct H16 {
    u16 v;
} H16;

typedef struct Rot3 {
    H16 x, y, z, w;
} Rot3;

typedef struct Obj {
    u8 pad0[0x4c];
    ds_ptr ptrs[4];
    u8 pad1[0x68 - 0x5c];
    ds_ptr mgr;
} Obj;

typedef struct Part {
    u8 pad0[0xb0];
    Vec3 pos;
    u8 pad1[0xc8 - 0xbc];
    Rot3 rot;
    u8 pad2[0xd0 - 0xce - 2];
    u8 rotDirty;
    u8 posDirty;
} Part;

typedef struct Src {
    s16 x, y, z, ang;
} Src;

void func_02091310(ds_ptr arg0_va, s32 arg1) {
    u32 i;

    if (func_02090678(DS_FIELD_R(ds_ptr, arg0_va, 0x68u)) == 0u) {
        return;
    }
    for (i = 0u; i < 4u; ++i) {
        ds_ptr part = DS_FIELD_R(ds_ptr, arg0_va, 0x4cu + i * 4u);
        ds_ptr sp;
        ds_ptr src;
        s32 vx, vy, vz, ang;
        u16 rx, ry, rz;

        if (part == 0u) {
            continue;
        }
        sp = func_02090668(DS_FIELD_R(ds_ptr, arg0_va, 0x68u), (u32)arg1, i);
        if (sp == 0u) {
            continue;
        }
        src = DS_FIELD_R(ds_ptr, sp, 0u);

        /* ldrsh [src+4]/[src+2]/[src+0], then lsl #12, with the x compare first. */
        vz = (s32)DS_FIELD_R(s16, src, 0x04u) << 12;
        vy = (s32)DS_FIELD_R(s16, src, 0x02u) << 12;
        vx = (s32)DS_FIELD_R(s16, src, 0x00u) << 12;
        if (DS_FIELD_R(s32, part, 0xb0u) != vx ||
            DS_FIELD_R(s32, part, 0xb4u) != vy ||
            DS_FIELD_R(s32, part, 0xb8u) != vz) {
            /* Vec3::operator= self-assignment guard: &part->pos vs &v. */
            if (DS_FIELD_PTR(s32, part, 0xb0u) != &vx) {
                DS_FIELD_W(s32, part, 0xb0u, vx);
                DS_FIELD_W(s32, part, 0xb4u, vy);
                DS_FIELD_W(s32, part, 0xb8u, vz);
            }
            DS_FIELD_W(u8, part, 0xd1u, 1u);
        }

        src = DS_FIELD_R(ds_ptr, sp, 0u);
        ang = DS_FIELD_R(s16, src, 0x06u);
        rx = 0u;
        rz = 0u;
        ry = (u16)((s32)(((s64)ang * 0x28BE60DB9391LL + 0x080000000000LL) >> 44));
        if (rx != DS_FIELD_R(u16, part, 0xc8u) ||
            ry != DS_FIELD_R(u16, part, 0xcau) ||
            rz != DS_FIELD_R(u16, part, 0xccu)) {
            DS_FIELD_W(u16, part, 0xc8u, rx);
            DS_FIELD_W(u16, part, 0xcau, ry);
            DS_FIELD_W(u16, part, 0xccu, rz);
            DS_FIELD_W(u8, part, 0xd0u, 1u);
        }
        DS_FIELD_W(u16, (ds_ptr)(part + 0x600u), 0xb4u,
                   DS_FIELD_R(u16, part, 0xcau));
        func_02010af0(part);
    }
}
