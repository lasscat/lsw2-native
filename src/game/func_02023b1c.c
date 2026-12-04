/* Converted from lsw2-cpp (func_02023b1c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02023b1c (48 bytes).
 * Names and types are inferred from the binary.
 */
void func_02023b1c(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr inner = DS_FIELD_R(ds_ptr, arg1, 0);
    switch (DS_FIELD_R(u16, inner, 0xC)) {
        case 1:
            if (DS_FIELD_R(u8, arg0, 0x1BC) != 1) {
                DS_FIELD_W(s32, arg0, 0x21C, (s32) (DS_FIELD_R(s32, arg0, 0x21C) + 1));
            }
            break;
        case 4:
            break;
    }
}
