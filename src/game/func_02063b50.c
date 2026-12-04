/* Converted from lsw2-cpp (func_02063b50) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02063b50 (68 bytes).
 * Names and types are inferred from the binary.
 */

ds_ptr func_02063b50(ds_ptr arg0) {
    s32 i;

    func_0205d6f8(arg0, 0xA);
    DS_FIELD_W(u8, arg0, 0x60, 0);
    for (i = 0; i < 4; i++) {
        DS_FIELD_W(u32, arg0, ((u32)i << 2) + 0x38, 0);
        DS_FIELD_W(u8, arg0, ((u32)i) + 0x48, 0);
        DS_FIELD_W(u8, arg0, ((u32)i) + 0x4C, 0);
    }
    return arg0;
}
