/* Converted from lsw2-cpp (func_020ba8d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020ba8d0 (120 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    s32 a;
    s32 b;
    s32 c;} S3;

void func_020ba8d0(s32 arg0) {
    S3 sp0;
    s32 *var_r4;
    s32 var_r1;

    if (arg0 == 0xFFFF) {
        return;
    }
    var_r4 = DS_ADDR(data_0210e0b4);
    var_r1 = 0x1F;
loop_3:
    if (DS_FIELD_R(u8, var_r4, 2) == 0xFF) {
        DS_FIELD_W(u16, var_r4, 0, arg0);
        func_020b8ecc((s32 *) &sp0);
        DS_FIELD_W(u8, var_r4, 2, func_020ba9f0(arg0, sp0));
        return;
    }
    var_r4 -= 1;
    var_r1 -= 1;
    if (var_r1 < 0) {
        return;
    }
    goto loop_3;
}
