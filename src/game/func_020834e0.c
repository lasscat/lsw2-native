/* Converted from lsw2-cpp (func_020834e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020834e0(ds_ptr arg0) {
    void *n;
    void *p;

    n = DS_FIELD_R(ds_ptr, DS_ADDR(data_021019f4) + DS_GLOBAL(s32, data_027e02a4) * 0x38, 4);
    if (n != NULL) {
        do {
            func_0208355c(arg0, DS_FIELD_R(s32, n, 0));
            n = DS_FIELD_R(ds_ptr, n, 4);
        } while (n != NULL);
    }
    p = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68);
    n = DS_FIELD_R(ds_ptr, (s8 *) p + 0x394, 0);
    if (n != NULL) {
        do {
            func_0208355c(arg0, DS_FIELD_R(s32, n, 0));
            n = DS_FIELD_R(ds_ptr, n, 4);
        } while (n != NULL);
    }
}
