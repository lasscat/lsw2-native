/* Converted from lsw2-cpp (func_02047788) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02047788(ds_ptr arg0) {
    ds_ptr p24;
    u32 i;
    s32 t;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe33c));
    p24 = DS_FIELD_R(ds_ptr, arg0, 0x24);
    if (p24 != 0u) {
        func_020b973c(p24);
        DS_FIELD_W(ds_ptr, arg0, 0x24, 0u);
    }
    for (i = 0; i < 2u; i++) {
        t = DS_FIELD_R(s32, arg0 + i * 4u, 0x1c);
        if (t == 0) {
            if (t != 0) {
                func_020bc190((ds_ptr) t);
                func_0205e84c(t);
            }
            DS_FIELD_W(s32, arg0 + i * 4u, 0x1c, 0);
        }
    }
    func_0205e84c((s32) arg0);
    return arg0;
}
