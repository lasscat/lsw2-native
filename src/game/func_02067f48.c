/* Converted from lsw2-cpp (func_02067f48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02067f48 (88 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_02067f48(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe76c));
    func_0206549c(arg0 + 4);
    DS_FIELD_W(s32, arg0, 0x3C, 0);
    DS_FIELD_W(s32, arg0, 0x40, 0);
    DS_FIELD_W(s32, arg0, 0x44, 0);
    DS_FIELD_W(s32, arg0, 0x48, 0);
    DS_FIELD_W(s32, arg0, 0x4C, 0);
    DS_FIELD_W(s8, arg0, 0x38, -1);
    DS_FIELD_W(s8, arg0, 0x50, 0);
    DS_FIELD_W(s32, arg0, 0x34, 0);
    DS_FIELD_W(s8, arg0, 0x39, 0);
    DS_FIELD_W(u8, arg0, 0x3A, 0xFF);
    return arg0;
}
