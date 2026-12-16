/* Converted from lsw2-cpp (func_0208c360) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208c360 (360 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_0208c360(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    ds_ptr var_r4;
    ds_ptr var_r8;
    ds_ptr entry_va;
    s32 var_r0;
    s32 var_r6;

    func_0208c588((s32)arg0, arg1, arg2);
    func_0206574c((ds_ptr)arg3, 3, 3 - 5);
    if (arg6 < 0x535) {
        var_r4 = game_text_decode_string(arg6);
        var_r0 = func_02065980(arg3, (s32)var_r4, 0xF0);
        var_r6 = 0;
        if (var_r0 > 2) {
            var_r6 = -12;
        }
        entry_va = arg0 + (u32)arg1 * 4u;
        arg4     = func_02065a78((ds_ptr)arg3, arg4, DS_FIELD_R(u8, entry_va, 0xE),
                                 DS_FIELD_R(u8, entry_va, 0xF) + var_r6, 0xF0, var_r4, arg5);
    }
    if (arg7 < 0x535) {
        var_r4 = game_text_decode_string(arg7);
        var_r0 = func_02065980(arg3, (s32)var_r4, 0xF0);
        var_r6 = 0;
        if (var_r0 > 1) {
            var_r6 = -12;
        }
        entry_va = arg0 + (u32)arg1 * 4u;
        arg4     = func_02065a78((ds_ptr)arg3, arg4, DS_FIELD_R(u8, entry_va, 0xE),
                                 DS_FIELD_R(u8, entry_va, 0xF) + 0x14 + var_r6, 0xF0, var_r4, arg5);
    }
    entry_va = arg0 + (u32)arg1 * 4u;
    DS_FIELD_W(u8, entry_va, 0xC, 1u);
    if (arg1 == 0) {
        u8 idx;
        DS_FIELD_W(u8, entry_va, 0xD, 0xAu);
        idx    = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A);
        var_r8 = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)idx * 4u) + 0xB0u;
        if (arg0 != var_r8) {
            DS_FIELD_W(s32, arg0, 0, DS_FIELD_R(s32, var_r8, 0));
            DS_FIELD_W(s32, arg0, 4, DS_FIELD_R(s32, var_r8, 4));
            DS_FIELD_W(s32, arg0, 8, DS_FIELD_R(s32, var_r8, 8));
        }
    }
    return arg4;
}
