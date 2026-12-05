/* Converted from lsw2-cpp (func_0204c6b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0204c6b8 (48 bytes).
 * Names and types are inferred from the binary.
 */

ds_ptr func_0204c6b8(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    u32 addr = (u32)arg0;
    u32 end = (u32)arg0 + 0x18u;

    do {
        DS_FIELD_W(u32, addr, 0, 0);
        addr += 4;
    } while (addr < end);

    func_0204c6e8(arg0, arg1);
    return arg0;
}
