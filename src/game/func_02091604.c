/* Converted from lsw2-cpp (func_02091604) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Obj {
    u8 pad0[0x4C];
    ds_ptr ptrs[4];
    u8 pad1[0x92E - 0x5C];
    s8 slot[4];
    u8 timer[4];} Obj;

void game_party_tick_pending_swaps(ds_ptr arg0_va) {
    Obj *arg0 = (arg0_va != 0u) ? DS_PTR(Obj, arg0_va) : NULL;
    s32 i;
    s32 v;
    s8 *q;

    for (i = 0; i < 4; i++) {
        if (arg0->timer[i] != 0) {
            arg0->timer[i]--;
        }
        if (arg0->ptrs[i] != 0) {
            v = arg0->slot[i];
            if (v >= 0 && arg0->timer[i] == 0) {
                q = (s8 *) arg0 + (u32) i;
                game_party_swap_slot_character(arg0_va, i, v);
                q[0x92E] = -1;
                q[0x932] = 10;
            }
        } else {
            arg0->slot[i] = -1;
        }
    }
}
