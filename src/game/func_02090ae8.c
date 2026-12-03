/* Converted from lsw2-cpp (func_02090ae8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02090ae8 (308 bytes).
 * Names and types are inferred from the binary.
 */
void func_02090ae8(ds_ptr arg0, s32 arg1, s32 arg2) {
    s32 temp_r4;
    s32 var_r3;
    s32 var_r4;
    ds_ptr temp_r2;
    void *temp_r5;
    void *var_r0;

    var_r3 = 0;
    var_r4 = arg2;
    do {
        temp_r2                         = arg0 + var_r3;
        DS_FIELD_W(s8, temp_r2, 0x92E, -1);
        var_r3 += 1;
        DS_FIELD_W(s8, temp_r2, 0x932, 0);
    } while (var_r3 < 4);
    func_020966c4(arg0);
    func_02055108(arg0 + 0x1A0);
    func_020556e0(DS_ADDR(data_027e0410));
    func_0209444c(arg0 + 0xA4, arg1);
    func_0208d41c(arg0 + 0x94);
    DS_FIELD_W(s32, arg0, 0x70, 0xF0);
    if (var_r4 == 0) {
        var_r4 += 1;
    }
    func_02090f3c(arg0, arg1, var_r4);
    func_0201cdb8(arg0 + 0x74, 0x210);
    DS_FIELD_W(s32, arg0, 0x44, func_02018420(DS_ADDR(data_02101ae4), 0));
    var_r0                       = func_0205e80c(0x74, 0, 4);
    if (var_r0 != NULL) {
        var_r0 = func_020acb18(var_r0, 0x5A8);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x40, var_r0);
    temp_r5                        = DS_FIELD_R(ds_ptr, var_r0, 8);
    temp_r4                        = DS_FIELD_R(s32, (temp_r5 + DS_FIELD_R(u16, temp_r5, 0xE)), 0xC);
    func_020c6240(temp_r5 + temp_r4, 0, 0x3F000000);
    func_020c6240(temp_r5 + temp_r4, 0, 0x1F0000);
    func_020c6240(temp_r5 + temp_r4, 0, 0xC0);
    func_020c6240(temp_r5 + temp_r4, 0, 0xF);
    func_0209100c(arg0, 1);
    DS_FIELD_W(s8, arg0, 0x924, 1);
}
