/* Converted from lsw2-cpp (func_0202f97c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202f97c (120 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_0202f97c(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdd84));
    if (DS_FIELD_R(s32, arg0, 0x24) != 0) {
        func_020184a0(DS_ADDR(data_02101ae4), DS_FIELD_R(s32, arg0, 0x24));
        DS_FIELD_W(s32, arg0, 0x24, 0);
    }
    if (DS_FIELD_R(s32, arg0, 0x28) != 0) {
        func_020184a0(DS_ADDR(data_02101ae4), DS_FIELD_R(s32, arg0, 0x28));
        DS_FIELD_W(s32, arg0, 0x28, 0);
    }
    const ds_ptr result = DS_FIELD_R(ds_ptr, arg0, 0x2C);
    if (result != 0) {
        func_020b973c(result);
        DS_FIELD_W(s32, arg0, 0x2C, 0);
    }
    func_0205e84c(arg0);
    return arg0;
}
