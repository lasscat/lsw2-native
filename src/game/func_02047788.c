/* Converted from lsw2-cpp (func_02047788) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02047788(ds_ptr arg0) {
    s32 *p = arg0;
    u32 i;
    s32 t;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe33c));
    if (DS_FIELD_R(s32, arg0, 0x24) != 0) {
        func_020b973c();
        DS_FIELD_W(s32, arg0, 0x24, 0);
    }
    for (i = 0; i < 2; i++) {
        t = p[7 + i];
        if (t == 0) {
            if (t != 0) {
                func_020bc190(t);
                func_0205e84c(t);
            }
            p[7 + i] = 0;
        }
    }
    func_0205e84c(arg0);
    return arg0;
}
