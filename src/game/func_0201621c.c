/* Converted from lsw2-cpp (func_0201621c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201621c (44 bytes).
 * Names and types are inferred from the binary.
 */
void func_0201621c(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr inner = DS_FIELD_R(ds_ptr, arg1, 0);
    switch (DS_FIELD_R(u16, inner, 0xC)) {
        case 1:
            DS_FIELD_R(s16, arg0, 0x1BE)++;
            break;
        case 4:
            break;
    }
}
