/* Converted from lsw2-cpp (func_0208ad84) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208ad84 (52 bytes).
 * Names and types are inferred from the binary.
 */

ds_ptr func_0208ad84(ds_ptr arg0) {
    ds_ptr tmp;
    s32 i;

    tmp = (ds_ptr)func_02053b14(arg0 + 8);
    for (i = 0; i < 0xB; i++) {
        DS_FIELD_W(u16, tmp, ((u32)i << 1) + 0x50, 0x40);
        DS_FIELD_W(u16, tmp, ((u32)i << 1) + 0x90, 0x40);
    }
    return tmp + 0x50;
}
