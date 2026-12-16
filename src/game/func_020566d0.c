/* Converted from lsw2-cpp (func_020566d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020566d0 (116 bytes).
 * Names and types are inferred from the binary.
 */
void func_020566d0(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    s8 var_ip;
    s8 var_r1;

    var_r1 = -1;
    var_ip = 0;
loop_1:
    if (*arg1 == DS_FIELD_R(u8, DS_PTR(u32, DS_ADDR(data_0210930c))[var_ip + 0x13], 0x6BB)) {
        var_r1 = var_ip;
    } else {
        var_ip += 1;
        if ((s32) var_ip < 4) {
            goto loop_1;
        }
    }
    if (((s8) (var_ip - 1) != var_r1) && (var_r1 != -1)) {
        game_party_swap_slots(DS_ADDR(data_0210930c), var_r1, arg1[1]);
    }
}
