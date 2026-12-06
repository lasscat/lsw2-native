#include "ds_compat.h"
#include "game_protos.h"

enum {
    FX_SHIFT = 12,
    FX_ONE   = 0x1000,
    FX_HALF  = 0x800
};

void func_020c044c(ds_ptr arg0, ds_ptr arg1) {
    s32 span;
    s32 inv;
    s32 *f        = DS_PTR(s32, arg0);
    s32 *g        = DS_PTR(s32, arg1);
    s32 *tbl_2f8  = DS_PTR(s32, DS_ADDR(data_0210e2f8));
    s32 *tbl_3f8  = DS_PTR(s32, DS_ADDR(data_0210e3f8));

    if (f[4] != 0) {
        span = (f[3] - f[2]) >> FX_SHIFT;
    } else {
        s32 factor = g[29];
        s64 prod_a = (s64)f[2] * factor + FX_HALF;
        s32 prod_b;
        prod_a = (s32)(prod_a >> FX_SHIFT);
        prod_b = (s32)(((s64)f[3] * factor + FX_HALF) >> FX_SHIFT);
        span   = (prod_b >> FX_SHIFT) - ((s32)prod_a >> FX_SHIFT);
    }
    inv = FX_Div(FX_ONE, span << FX_SHIFT);
    if (f[5] >= 0) {
        s32 d = f[5];
        d -= g[12];
        d            = (s32)(((s64)d * inv + FX_HALF) >> FX_SHIFT);
        tbl_2f8[g[19]] = d;
    } else {
        tbl_2f8[g[19]] = 0;
    }
    if (f[6] >= 0) {
        s32 d = f[6];
        d -= g[13];
        d            = (s32)(((s64)d * inv + FX_HALF) >> FX_SHIFT);
        tbl_3f8[g[19]] = d;
    } else {
        tbl_3f8[g[19]] = 0;
    }
}
