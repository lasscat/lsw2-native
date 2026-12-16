/* Converted from lsw2-cpp (func_02057cb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02057cb8 (64 bytes).
 * Names and types are inferred from the binary.
 */

void func_02057cb8(s32 arg0, ds_ptr arg1_va) {
    s16 *arg1 = (arg1_va != 0u) ? DS_PTR(s16, arg1_va) : NULL;
    s32 a;
    s32 b;
    s32 c;
    ds_ptr sp0 = ds_stack_alloc(3 * sizeof(s32));

    a = arg1[0] << 0xC;
    c = arg1[2] << 0xC;
    b = arg1[1] << 0xC;
    DS_FIELD_W(s32, sp0, 0, a);
    DS_FIELD_W(s32, sp0, 4, b);
    DS_FIELD_W(s32, sp0, 8, c);
    func_020a98f8((s32) game_camera_get(), sp0);
}
