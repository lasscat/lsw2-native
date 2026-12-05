/* Converted from lsw2-cpp (func_020624ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*callback_fn)(ds_ptr, ds_ptr);

void func_020624ec(ds_ptr arg0) {
    DS_ICALL(DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_027e03a0), 0xC),
             callback_fn, DS_ADDR(data_027e03a0), arg0);
    func_02055854(DS_ADDR(data_027e0410), arg0);
    DS_GLOBAL(u8, data_021042c4) -= 1;
    if (DS_FIELD_R(u16, arg0, 0xC) != 0xFFFF) {
        return;
    }
    func_0205e860(DS_FIELD_R(s32, arg0, 0));
}
