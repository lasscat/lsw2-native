/* Converted from lsw2-cpp (func_02047714) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02047714(ds_ptr arg0) {
    u32 i;
    ds_ptr f24;
    ds_ptr t;

    DS_FIELD_W(ds_ptr, arg0, 0u, DS_ADDR(data_020fe33c));
    f24 = DS_FIELD_R(ds_ptr, arg0, 0x24u);
    if (f24 != 0u) {
        func_020b973c(f24);
        DS_FIELD_W(ds_ptr, arg0, 0x24u, 0u);
    }
    for (i = 0u; i < 2u; i++) {
        t = DS_FIELD_R(ds_ptr, arg0 + i * 4u, 0x1Cu);
        if (t == 0u) {
            if (t != 0u) {
                func_020bc190(t);
                func_0205e84c((s32)t);
            }
            DS_FIELD_W(ds_ptr, arg0 + i * 4u, 0x1Cu, 0u);
        }
    }
    return arg0;
}
