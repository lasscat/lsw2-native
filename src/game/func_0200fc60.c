/* Converted from lsw2-cpp (func_0200fc60) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad[0xFC];
    s32 fc;} Glb;

void func_0200fc60(ds_ptr arg0, s32 arg1) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr sp   = ds_stack_alloc(0x70u);
    ds_ptr g    = sp + 0x28u;    /* G at sp+0x28: a +0x24, b +0x30, c +0x3c, f44 +0x44, f45 +0x45 */
    ds_ptr k    = sp + 0x1cu;    /* V3 k */
    ds_ptr c    = sp + 0x8u;     /* u16 c[4] */
    ds_ptr t    = sp + 0x10u;    /* V3 t */
    ds_ptr gp;
    s32 d;

    DS_FIELD_W(s32, k, 0x0u, 0x1000);
    DS_FIELD_W(s32, k, 0x4u, 0x1000);
    DS_FIELD_W(s32, k, 0x8u, 0x1000);
    DS_FIELD_W(u16, c, 0x0u, 0);
    DS_FIELD_W(u16, c, 0x2u, 0);
    DS_FIELD_W(u16, c, 0x4u, 0);
    gp = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x40u);
    func_020accac(g, arg0, c, k);
    DS_FIELD_W(s32, t, 0x0u, arg1);
    DS_FIELD_W(s32, t, 0x4u, arg1);
    DS_FIELD_W(s32, t, 0x8u, arg1);
    d = (DS_FIELD_R(s32, g, 0x30u) != arg1) ||
        (DS_FIELD_R(s32, g, 0x34u) != arg1) ||
        (DS_FIELD_R(s32, g, 0x38u) != arg1);
    if (d) {
        if (g + 0x30u != t) {                 /* &g.b != tp */
            DS_FIELD_W(s32, g, 0x30u, DS_FIELD_R(s32, t, 0x0u));
            DS_FIELD_W(s32, g, 0x34u, DS_FIELD_R(s32, t, 0x4u));
            DS_FIELD_W(s32, g, 0x38u, DS_FIELD_R(s32, t, 0x8u));
        }
        DS_FIELD_W(u8, g, 0x45u, 1);
    }
    func_020c4304(g + 0x30u);                 /* &g.b */
    func_020c42dc(g + 0x24u);                 /* &g.a */
    if (DS_FIELD_R(u8, g, 0x44u) != 0) {
        DS_FIELD_W(u8, g, 0x45u, 1);
        DS_FIELD_W(u8, g, 0x44u, 0);
        func_01ffa6f8(g, g + 0x3cu);           /* g, g.c */
    }
    MI_Copy36B(g, DS_ADDR(data_027e0cd0));
    DS_GLOBAL(Glb, NNS_G3dGlb).fc &= ~0xa4;
    NNS_G3dGlbPolygonAttr(1, 3, 1, 0, 8, 0x8000);
    func_020acbfc(gp);
    NNS_G3dGlbPolygonAttr(0, 3, 2, 2, 8, 0x8000);
    func_020acbfc(gp);
    ds_stack_restore(mark);
}
