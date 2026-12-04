/* Converted from lsw2-cpp (func_02075fe0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Holder {
    s32 pad[3];
    ds_ptr items[4];} Holder;

void func_02075fe0(ds_ptr base_va) {
    Holder *base = (base_va != 0u) ? DS_PTR(Holder, base_va) : NULL;
    s32 i = 0;
    do {
        ds_ptr p = base->items[i];
        ++i;
        DS_PTR(s32, p)[2] &= ~1;
    } while (i < 4);
}
