/* Converted from lsw2-cpp (func_0205665c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205665c(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    s8 i;
    s8 found;
    s8 last;
    ds_ptr slot;

    found = -1;
    i     = 0;
    do {
        slot = DS_PTR(u32, DS_ADDR(data_0210930c))[i + 0x13];
        if (slot == 0U) {
            break;
        }
        if (*arg1 == DS_FIELD_R(u8, slot, 0x6BB)) {
            found = i;
        }
        i += 1;
    } while (i < 4);
    last = i - 1;
    if ((last != found) && (found != -1)) {
        game_party_swap_slots(DS_ADDR(data_0210930c), found, last);
    }
}
