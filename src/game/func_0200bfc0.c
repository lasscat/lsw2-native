/* Converted from lsw2-cpp (func_0200bfc0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0200bfc0 (44 bytes).
 * Names and types are inferred from the binary.
 */
void func_0200bfc0(ds_ptr arg0, ds_ptr arg1_va) {
    s32 *arg1 = (arg1_va != 0u) ? DS_PTR(s32, arg1_va) : NULL;
    s32 v;

    if (arg0 == NULL) {
        return;
    }
    DS_FIELD_W(s8, arg0, 0x1D0, 1);
    v                             = *arg1;
    DS_FIELD_W(s32, arg0, 0x1CC, v);
    DS_VCALL(arg0, 0x44, s32(*)(ds_ptr, s32), arg0, v);
}
