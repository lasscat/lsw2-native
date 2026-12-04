/* Converted from lsw2-cpp (func_02097b28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02097b28 (64 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_02097b28(ds_ptr arg0) {
    func_020975f4(arg0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff924));
    DS_FIELD_W(u8, arg0, 0x3B, 0xFF);
    DS_FIELD_W(s8, arg0, 0x3C, 0);
    DS_FIELD_W(s8, arg0, 0x3D, 0);
    DS_FIELD_W(s8, arg0, 0x3E, 0);
    DS_FIELD_W(s8, arg0, 0x1C, 5);
    return arg0;
}
