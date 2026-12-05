/* Converted from lsw2-cpp (func_020036c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*callback_fn)(ds_ptr, ds_ptr);

ds_ptr func_020036c4(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fccc8));
    if (func_020b9304(DS_FIELD_R(s32, arg0, 0x6E4)) != 0) {
        func_020b9068(DS_FIELD_R(s32, arg0, 0x6E4));
    }
    DS_ICALL(DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_027e0308), 0xC),
             callback_fn, DS_ADDR(data_027e0308), arg0);
    func_0202beb0(arg0 + 0x5E0);
    func_0200c22c(arg0);
    func_0205e84c(arg0);
    return arg0;
}
