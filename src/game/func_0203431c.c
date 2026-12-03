/* Converted from lsw2-cpp (func_0203431c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0203431c (52 bytes).
 * Names and types are inferred from the binary.
 */

void func_0203431c(ds_ptr arg0) {
    volatile u16 sp0;
    u16 temp_r2;

    func_0202faac();
    temp_r2                      = DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0xCA);
    sp0                          = temp_r2;
    DS_FIELD_W(u16, arg0, 0x44, temp_r2);
    func_02034bd0(arg0, 1, temp_r2);
}
