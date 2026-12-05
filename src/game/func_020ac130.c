/* Converted from lsw2-cpp (func_020ac130) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020ac130 (328 bytes).
 *
 * Fills four 16-byte light entries of the caller's scene struct: each gets an
 * (x, y, z) vector, the diffuse colour (*diffuse) and enabled = 1. The vector
 * component func_02007f24 produces is 0.9 converted to fixed point (the
 * callee multiplies by 4096.0 and truncates):
 *   entry 0: (+0.9, k, k)   entry 1: (-0.9, k, k)
 *   entry 2: (k, k, +0.9)   entry 3: (k, k, -0.9)
 * where k = DS_GLOBAL(s32, data_020ff9a8). Then the global material colours are set:
 * diffuse/ambient from the two GXRgb arguments (no vertex colour), and
 * specular 0x1f (GX_RGB red 31) with emission 0 and the shininess table on.
 * Caller func_020abf98 passes white (31,31,31) as diffuse and grey (12,12,12)
 * as ambient.
 */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u16 color;
    u8 enabled;
    u8 pad;} Light;

typedef struct {
    Light l[4];} Lights;

static inline s32 negp(ds_ptr a) {
    s32 r  = DS_FIELD_R(s32, a, 0);
    ds_ptr p = a; // FAKE: local copy + always-true null test keeps the add rX,sp / ldr form (see func_020351c0)
    if (p) {
        r = -DS_FIELD_R(s32, p, 0);
    }
    return r;
}

enum {
    SPECULAR_COLOR = 0x1f,
};

void func_020ac130(ds_ptr arg0_va, ds_ptr diffuse_va, ds_ptr ambient_va) {
    Lights *arg0 = (arg0_va != 0u) ? DS_PTR(Lights, arg0_va) : NULL;
    u16 *diffuse = (diffuse_va != 0u) ? DS_PTR(u16, diffuse_va) : NULL;
    u16 *ambient = (ambient_va != 0u) ? DS_PTR(u16, ambient_va) : NULL;
    s32 nz;
    ds_ptr mark = ds_stack_mark();
    /* Four s32 words in the DS scratch stack, at sp+12/+8/+4/+0. */
    ds_ptr wk = ds_stack_alloc(16);
    ds_ptr a_va = wk + 12;
    ds_ptr b_va = wk + 8;
    ds_ptr c_va = wk + 4;
    ds_ptr d_va = wk + 0;

    arg0->l[0].color = *diffuse;
    func_02007f24(a_va, 0.9);
    arg0->l[0].x       = DS_FIELD_R(s32, a_va, 0);
    arg0->l[0].y       = DS_GLOBAL(s32, data_020ff9a8);
    arg0->l[0].z       = DS_GLOBAL(s32, data_020ff9a8);
    arg0->l[0].enabled = 1;

    arg0->l[1].color = *diffuse;
    func_02007f24(b_va, 0.9);
    arg0->l[1].x       = negp(b_va);
    arg0->l[1].y       = DS_GLOBAL(s32, data_020ff9a8);
    arg0->l[1].z       = DS_GLOBAL(s32, data_020ff9a8);
    arg0->l[1].enabled = 1;

    arg0->l[2].color = *diffuse;
    func_02007f24(c_va, 0.9);
    arg0->l[2].x       = DS_GLOBAL(s32, data_020ff9a8);
    arg0->l[2].y       = DS_GLOBAL(s32, data_020ff9a8);
    arg0->l[2].z       = DS_FIELD_R(s32, c_va, 0);
    arg0->l[2].enabled = 1;

    arg0->l[3].color = *diffuse;
    func_02007f24(d_va, 0.9);
    nz                 = negp(d_va); // FAKE: negation hoisted above the data loads, as in the original schedule
    arg0->l[3].x       = DS_GLOBAL(s32, data_020ff9a8);
    arg0->l[3].y       = DS_GLOBAL(s32, data_020ff9a8);
    arg0->l[3].z       = nz;
    arg0->l[3].enabled = 1;

    NNS_G3dGlbMaterialColorDiffAmb(*diffuse, *ambient, 0);
    NNS_G3dGlbMaterialColorSpecEmi(SPECULAR_COLOR, 0, 1);
    ds_stack_restore(mark);
}
