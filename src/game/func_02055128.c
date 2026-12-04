/* Converted from lsw2-cpp (func_02055128) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02055128(ds_ptr obj, ds_ptr p) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr v_va    = ds_stack_alloc(24u);
    s32 *v         = DS_PTR(s32, v_va);
    s32 *b         = v;
    s32 x0;
    s32 shx;
    s32 limx;
    s32 y0;
    s32 limy;
    s32 shy;
    s32 x;
    s32 y;

    do {
        *b++ = 0;
    } while (b < v + 6);

    func_02055210(obj, p);
    func_02017e8c(p, v_va);

    x0   = v[0] >> (func_0201aaec() + 5);
    shx  = func_0201aaec() + 5;
    limx = v[1];
    y0   = v[4] >> (func_0201aaec() + 5);
    shy  = func_0201aaec();
    shy += 5;
    limy = v[5];

    for (y = y0; y <= (limy >> shy); y++) {
        for (x = x0; x <= (limx >> shx); x++) {
            ds_ptr cell = obj + 0x24u;
            cell += (((u32) x) << 28) >> 22;
            cell += (((u32) y) << 28) >> 26;
            func_020554cc((s32) obj, p, cell);
        }
    }
    ds_stack_restore(sp_mark);
}
