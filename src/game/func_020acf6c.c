/* Converted from lsw2-cpp (func_020acf6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x94];
    s32 m[16];
    u8 pad1[0x154 - 0xd4];
    s32 near;
    s32 far;
    u16 fovY;
    u16 fovX;
    u32 flags;
    u8 ortho;
    u8 pad2[3];
    s32 vp[4];
    s32 orthoW;
    s32 orthoH;} Cam;

void func_020acf6c(ds_ptr c_va) {
    Cam *c = (c_va != 0u) ? DS_PTR(Cam, c_va) : NULL;
    s32 q;
    s32 i0;
    s32 i1;

    if (!((c->flags << 29) >> 31)) {
        return;
    }
    if (c->ortho == 0) {
        c->flags &= ~4;
        func_020ad0a8(c_va);
        func_020cf528(c_va + 0x94);
        i0       = (c->fovY >> 5) * 2;
        i1       = (c->fovX >> 5) * 2;
        q        = FX_Div(c->far, c->far - c->near);
        c->m[0]  = (DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(i0 + 1) << 1) << 12) / DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)i0 << 1);
        c->m[5]  = (DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(i1 + 1) << 1) << 12) / DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)i1 << 1);
        c->m[10] = -q;
        c->m[14] = (s32) (((s64) (-q) * c->near + 0x800) >> 12);
        c->m[11] = -0x1000;
    } else {
        c->flags &= ~4;
        G3i_OrthoW_(c->orthoH, 0, 0, c->orthoW, c->near, c->far, 0x1000, 0, c_va + 0x94);
    }
}
