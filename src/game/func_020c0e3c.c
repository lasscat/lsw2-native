/* Converted from lsw2-cpp (func_020c0e3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020c0e3c(ds_ptr self) {
    (void) DS_ICALL(DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncFreeTexVram), s32 (*)(s32), DS_FIELD_R(s32, self, 0x48u));
    if (DS_FIELD_R(u32, self, 0x30u) != 0u) {
        (void) DS_ICALL(DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncFreePlttVram), s32 (*)(s32), DS_FIELD_R(s32, self, 0x4Cu));
    }
    DS_FIELD_W(u8, self, 0x15u, 0u);
}
