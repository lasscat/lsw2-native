/* Converted from lsw2-cpp (func_0205e234) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205e234(ds_ptr arg0) {
    s32 *arr = DS_PTR(s32, arg0);
    s32 i    = 0;

    if ((s32) DS_FIELD_R(u8, arg0, 0x22) > 0) {
        do {
            s32 t = arr[i + 9];
            if (t != 0) {
                func_020e4858(t, 0x18, 8, DS_ADDR(func_0205ded0));
            }
            arr[i + 9] = 0;
            i += 1;
        } while (i < (s32) DS_FIELD_R(u8, arg0, 0x22));
    }
    func_0205dfe8(arg0);
}
