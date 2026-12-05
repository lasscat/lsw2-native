/* Converted from lsw2-cpp (func_0209f9d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209f9d8 (80 bytes).
 * Names and types are inferred from the binary.
 */
void func_0209f9d8(ds_ptr arg0) {
    s32 sp4;
    volatile s32 sp0;
    s32 *sp4p;
    ds_ptr temp_r1;

    temp_r1 = DS_FIELD_R(ds_ptr, arg0, 0x74);
    if (temp_r1 == 0) {
        return;
    }
    sp4p = &sp4;
    if (temp_r1 == 0) {
        sp4 = 0;
    } else {
        sp4 = DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, temp_r1, 8), 4) << 0xC;
    }
    sp0                                                 = *sp4p;
    (void)sp0;
    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, arg0, 0x74), 0, *sp4p);
}
