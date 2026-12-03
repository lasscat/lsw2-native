/* Converted from lsw2-cpp (func_02038610) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02038610 (68 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_02038610(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe090));
    if (DS_FIELD_R(u8, arg0, 0x19) == 0) {
        func_02038aa8(arg0);
    }
    if (DS_FIELD_R(s32, arg0, 0x14) != 0) {
        func_020b973c();
        DS_FIELD_W(s32, arg0, 0x14, 0);
    }
    return arg0;
}
