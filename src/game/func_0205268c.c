/* Converted from lsw2-cpp (func_0205268c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205268c (80 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_0205268c(ds_ptr arg0, s32 arg1, s32 arg2) {
    s16 *p = DS_PTR(s16, arg0);
    s32 a;
    s32 b;
    s32 c;
    s32 sp0[3];

    a      = p[0] << 0xC;
    c      = p[2] << 0xC;
    b      = p[1] << 0xC;
    sp0[0] = a;
    sp0[1] = b;
    sp0[2] = c;
    func_02094930(DS_ADDR(data_021093b0), ds_host_to_va(sp0), arg2, arg0 + 8);
    return 0;
}
