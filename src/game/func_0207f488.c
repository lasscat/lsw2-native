/* Converted from lsw2-cpp (func_0207f488) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0207f488 (60 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_0207f488(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    func_02062694(arg0, 0, 0);
    *arg0 = DS_ADDR(data_020ff26c);
    func_0205d6f8((s32 **) ((s8 *) arg0 + 8), 0xA);
    func_0207f4c4(arg0);
    return arg0;
}
