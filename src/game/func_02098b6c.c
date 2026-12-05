/* Converted from lsw2-cpp (func_02098b6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02098b6c(ds_ptr arg0) {
    ds_ptr obj;
    ds_ptr vtbl;
    ds_ptr slot;
    func_02072e54();
    obj = DS_GLOBAL(ds_ptr, data_021092f4);
    if (obj != 0) {
        func_02062a40(DS_FIELD_R(u16, arg0, 0x2B04));
        vtbl = DS_FIELD_R(ds_ptr, obj, 0x0);
        slot = DS_FIELD_R(ds_ptr, vtbl, 0x18);
        DS_ICALL(slot, void (*)(ds_ptr, s32), obj, 1);
    }
    func_0200fa74((DS_GLOBAL(s32, data_027e02a4) * 0x38) + DS_ADDR(data_021019f4));
}
