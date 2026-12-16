/* Converted from lsw2-cpp (func_020846c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020846c0 (188 bytes).
 * Names and types are inferred from the binary.
 */
void func_020846c0(ds_ptr arg0) {
    u32 var_r4;
    ds_ptr var_r5;

    if (DS_FIELD_R(u8, arg0, 0xEB9) != 0) {
        MI_StopDma(2);
        DS_FIELD_W(u8, arg0, 0xEB9, 0U);
    }
    func_02060694(arg0 + 0x30);
    func_0205e860(DS_FIELD_R(s32, arg0, 0xD08));
    func_02053f80(DS_ADDR(data_02101b98));
    func_0200fa74((DS_GLOBAL(s32, data_027e02a4) * 0x38) + DS_ADDR(data_021019f4));
    game_display_clear_control_bits(DS_ADDR(data_02101b98), 0x2000);
    func_02053f80(DS_ADDR(data_02101b78));
    func_020b9204();
    if (DS_FIELD_R(u8, arg0, 0xEBA) != 0) {
        return;
    }
    var_r5 = DS_ADDR(data_02104d94);
    var_r4 = 0;
    do {
        func_0208562c(var_r5);
        var_r4 += 1;
        var_r5 += 0xC;
    } while (var_r4 < 4U);
    func_0208c628(DS_ADDR(data_02104dc4));
}
