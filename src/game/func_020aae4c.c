/* Converted from lsw2-cpp (func_020aae4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void *(*VFunc)(void **, s32);

void func_020aae4c(ds_ptr out_va, ds_ptr a1, u8 a2) {
    s16 *out = (out_va != 0u) ? DS_PTR(s16, out_va) : NULL;
    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        VFunc fnptr = (VFunc) DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_021092f4), 0);
        out[0]      = DS_FIELD_R(u16, fnptr(DS_GLOBAL(ds_ptr, data_021092f4), a2), 0x6a);
    } else if (a2 == 0) {
        out[0] = DS_FIELD_R(u16, a1, 0x42);
    } else {
        out[0] = 0;
    }
}
