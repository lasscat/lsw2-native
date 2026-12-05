/* Converted from lsw2-cpp (func_02019f74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Geometry-engine command ids (DS hardware) and the parameters used here. */
enum {
    GE_OP_MTX_MODE     = 0x10,
    GE_OP_MTX_IDENTITY = 0x15,
    GE_OP_TEXCOORD     = 0x22,
    GE_OP_VTX_16       = 0x23,
    GE_OP_VTX_XY       = 0x25,
    GE_OP_POLYGON_ATTR = 0x29,
    GE_OP_PLTT_BASE    = 0x2b,
    GE_OP_DIF_AMB      = 0x30,
    GE_OP_SPE_EMI      = 0x31,
    GE_OP_BEGIN_VTXS   = 0x40,
    GE_OP_END_VTXS     = 0x41
};

enum {
    MTX_MODE_POSITION_VECTOR = 2,
    MTX_MODE_TEXTURE         = 3,
    BEGIN_QUADS              = 1,
    TEXFMT_PLTT4             = 2,
    DIF_AMB_WHITE            = 0x7fffffff,
    SPE_EMI_WHITE            = 0xffff,
    POLY_ATTR_BASE           = 0x80c0,
    VTX_XY_MINUS_MINUS = 0xf800f800,
    VTX_XY_PLUS_MINUS  = 0xf8000800,
    VTX_XY_PLUS_PLUS   = 0x08000800,
    VTX_XY_MINUS_PLUS  = 0x0800f800
};

typedef struct {
    u8 pad0[0xc];
    s32 fmt;
} TexInfo;

typedef struct {
    u8 pad0[0x8];
    u32 key;
} PlttInfo;

typedef struct {
    u8 pad0[0xd4];
    ds_ptr tex;
    ds_ptr pltt;
    s32 s0;
    s32 t0;
    s32 s1;
    s32 t1;
    u8 padEC[0xf4 - 0xec];
    u8 alpha;
    u8 flip;
} TexQuad;

/* ARM writes each command parameter into a stack slot and passes that slot's
 * DS address to the geometry engine. Each helper keeps its own NNS call site. */
static inline void GeCmd1(ds_ptr param_va, s32 op, u32 v) {
    DS_FIELD_W(u32, param_va, 0u, v);
    NNS_G3dGeBufferOP_N(op, param_va, 1u);
}

/* fx32 texcoords to the packed fx16 (s low, t high) TEXCOORD parameter. */
static inline void GeTexCoord(ds_ptr param_va, s32 s, s32 t) {
    u32 x = (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16);
    DS_FIELD_W(u32, param_va, 0u, x);
    NNS_G3dGeBufferOP_N(GE_OP_TEXCOORD, param_va, 1u);
}

static inline void GeVtx(ds_ptr pair_va, u32 xy, u32 z) {
    DS_FIELD_W(u32, pair_va, 0u, xy);
    DS_FIELD_W(u32, pair_va, 4u, z);
    NNS_G3dGeBufferOP_N(GE_OP_VTX_16, pair_va, 2u);
}

/* Draws a textured unit quad with identity texture matrix and four texcoords. */
void func_02019f74(ds_ptr quad_va) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr param_va = ds_stack_alloc(4u);
    ds_ptr pair_va = ds_stack_alloc(8u);
    ds_ptr tex = DS_FIELD_R(ds_ptr, quad_va, 0xd4u);
    ds_ptr pltt = DS_FIELD_R(ds_ptr, quad_va, 0xd8u);
    s32 s0 = DS_FIELD_R(s32, quad_va, 0xdcu);
    s32 t0 = DS_FIELD_R(s32, quad_va, 0xe0u);
    s32 s1 = DS_FIELD_R(s32, quad_va, 0xe4u);
    s32 t1 = DS_FIELD_R(s32, quad_va, 0xe8u);
    u32 alpha = DS_FIELD_R(u8, quad_va, 0xf4u);
    u8 flip = DS_FIELD_R(u8, quad_va, 0xf5u);

    if (tex != 0u) {
        func_0205a148(tex);
    }
    if (pltt != 0u) {
        u32 key = DS_FIELD_R(u32, pltt, 0x08u);
        u32 shift = 4u - ((DS_FIELD_R(s32, tex, 0x0cu) == TEXFMT_PLTT4) ? 1u : 0u);
        GeCmd1(param_va, GE_OP_PLTT_BASE, ((key & 0xffffu) << 3) >> shift);
    }
    GeCmd1(param_va, GE_OP_MTX_MODE, (u32)MTX_MODE_TEXTURE);
    NNS_G3dGeBufferOP_N(GE_OP_MTX_IDENTITY, 0u, 0u);
    GeCmd1(param_va, GE_OP_MTX_MODE, (u32)MTX_MODE_POSITION_VECTOR);
    GeCmd1(param_va, GE_OP_DIF_AMB, (u32)DIF_AMB_WHITE);
    GeCmd1(param_va, GE_OP_SPE_EMI, (u32)SPE_EMI_WHITE);
    GeCmd1(param_va, GE_OP_POLYGON_ATTR, (u32)POLY_ATTR_BASE | (alpha << 16));
    GeCmd1(param_va, GE_OP_BEGIN_VTXS, (u32)BEGIN_QUADS);

    if (flip != 0u) {
        GeTexCoord(param_va, s0, t0);
        GeVtx(pair_va, (u32)VTX_XY_MINUS_MINUS, 0u);
        GeTexCoord(param_va, s1, t0);
        GeCmd1(param_va, GE_OP_VTX_XY, (u32)VTX_XY_PLUS_MINUS);
        GeTexCoord(param_va, s1, t1);
        GeCmd1(param_va, GE_OP_VTX_XY, (u32)VTX_XY_PLUS_PLUS);
        GeTexCoord(param_va, s0, t1);
        GeCmd1(param_va, GE_OP_VTX_XY, (u32)VTX_XY_MINUS_PLUS);
    } else {
        GeTexCoord(param_va, s0, t1);
        GeVtx(pair_va, (u32)VTX_XY_MINUS_MINUS, 0u);
        GeTexCoord(param_va, s1, t1);
        GeCmd1(param_va, GE_OP_VTX_XY, (u32)VTX_XY_PLUS_MINUS);
        GeTexCoord(param_va, s1, t0);
        GeCmd1(param_va, GE_OP_VTX_XY, (u32)VTX_XY_PLUS_PLUS);
        GeTexCoord(param_va, s0, t0);
        GeCmd1(param_va, GE_OP_VTX_XY, (u32)VTX_XY_MINUS_PLUS);
    }
    NNS_G3dGeBufferOP_N(GE_OP_END_VTXS, 0u, 0u);
    ds_stack_restore(mark);
}
