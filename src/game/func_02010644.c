/* Converted from lsw2-cpp (func_02010644) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad[0x80];
    u32 lightVec[4];
    u8 pad90[0x18];
    u32 lightColor[4];
    u8 pad_b8[0x44];
    s32 fc;} Glb;

enum {
    LIGHT_COMP_MASK = 0x3FF,
    GLB_DIRTY_CLEAR = 0xA4,
    OBJ_HIDDEN      = 0x8,
    OBJ_OPAQUE      = 0x1000,
    POLY_ID_MASK    = 0x3F,
    ALPHA_DEFAULT   = 0x8000,
};

void func_02010644(ds_ptr o) {
    s32 k;
    u16 f;
    s32 alpha;

    DS_FIELD_W(u8, o, 0xD1u, 0);                       /* o->g.f45 = 0 */
    f = DS_FIELD_R(u16, o, 0x1A8u);                    /* ldrh [r4+0x100,#0xa8] */
    if (f & OBJ_HIDDEN) {
        return;
    }
    alpha = ALPHA_DEFAULT;
    if (f & OBJ_OPAQUE) {
        alpha = 0;
    }
    NNS_G3dGlbPolygonAttr(0xF, 0, 2,
                          DS_FIELD_R(u16, DS_ADDR(data_027e0874), 0x56u),
                          DS_FIELD_R(u8, o, 0x1AEu), alpha);
    DS_FIELD_W(u16, DS_ADDR(data_027e0874), 0x56u,
               (u16)((DS_FIELD_R(u16, DS_ADDR(data_027e0874), 0x56u) + 1u) & POLY_ID_MASK));
    func_020932e8(DS_ADDR(data_0210930c));
    func_01ffa520(DS_ADDR(data_027e03a0), o + 0xB0u, 3); /* o->g.a */
    if (DS_FIELD_R(u16, o, 0xCu) <= 2u) {
        func_0200ba44(o + 0x69Cu);                     /* o + 0x29c + 0x400 */
    }
    for (k = 0; k < 4; k++) {
        ds_ptr light = DS_ADDR(data_027e0874) + (u32)k * 16u;
        s32 x = DS_FIELD_R(s32, light, 0x0u);
        s32 y = DS_FIELD_R(s32, light, 0x4u);
        s32 z = DS_FIELD_R(s32, light, 0x8u);
        u16 color = DS_FIELD_R(u16, light, 0xCu);

        DS_GLOBAL(Glb, NNS_G3dGlb).lightVec[k] =
            ((u32)(((s16)x >> 3) & LIGHT_COMP_MASK)) |
            ((u32)(((s16)y >> 3) & LIGHT_COMP_MASK) << 10) |
            ((u32)(((s16)z >> 3) & LIGHT_COMP_MASK) << 20) |
            ((u32)k << 30);
        DS_GLOBAL(Glb, NNS_G3dGlb).lightColor[k] = ((u32)k << 30) | (u32)color;
    }
    func_020c4304(o + 0xBCu);                          /* o->g.b */
    func_020c42dc(o + 0xB0u);                          /* o->g.a */
    if (DS_FIELD_R(u8, o, 0xD0u) != 0u) {              /* o->g.f44 */
        DS_FIELD_W(u8, o, 0xD1u, 1u);                  /* o->g.f45 = 1 */
        DS_FIELD_W(u8, o, 0xD0u, 0u);                  /* o->g.f44 = 0 */
        func_01ffa6f8(o + 0x8Cu, o + 0xC8u);           /* &o->g, o->g.c */
    }
    MI_Copy36B(o + 0x8Cu, DS_ADDR(data_027e0cd0));     /* &o->g */
    DS_GLOBAL(Glb, NNS_G3dGlb).fc &= ~GLB_DIRTY_CLEAR;
    func_020acbfc(o + 0xD4u);
}
