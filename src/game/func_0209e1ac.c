/* Converted from lsw2-cpp (func_0209e1ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209e1ac (396 bytes).
 *
 * The function sets up a four-line text block inside "this" (offsets 0x28 and
 * 0x38 hold the widget state), asks the global manager behind DS_ADDR(data_02107860)
 * for the current layout (its field 0x3c decides the column count, its field
 * 0x40 selects the per-line string id) and then draws four lines of 0x28
 * pixels each.
 *
 * The address of DS_ADDR(data_02107860) is kept in a local ds_ptr so that the
 * compiler holds it in a callee saved register (the value itself is reloaded
 * after every call, exactly like the original code).
 */
void func_0209e1ac(ds_ptr arg0) {
    s32 var_r7;
    s32 var_r8;
    s32 var_id;
    u8 var_sb;
    u32 var_v;
    ds_ptr sp;

    func_0205365c(arg0 + 0x28, 0);
    func_0206574c(arg0 + 0x38, 6, -2);
    var_r7 = func_02065be8(arg0 + 0x38, 1, 0x80, 8, game_text_decode_string(0x29D), 1);
    sp     = DS_ADDR(data_02107860);
    func_02066168(arg0 + 0x38, game_text_decode_string(DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, sp, 0), 0x34) + 0x29F));
    var_v  = DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, sp, 0), 0x3C);
    var_r8 = 1;
    if (var_v < 0x3C) {
        var_r8 = 0;
        func_020661c4(arg0 + 0x38, var_v);
    } else {
        func_020661c4(arg0 + 0x38, var_v / 60);
    }
    func_02066188(arg0 + 0x38, game_text_decode_string(DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, sp, 0), 0x40) + 0xC9));
    var_sb = 0;
    do {
        if (var_sb == DS_FIELD_R(u8, arg0, 0xAC) &&
            DS_ICALL(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_021092f4), 0), 0x1C),
                     s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4)) == 0) {
            func_0206574c(arg0 + 0x38, 3, -2);
        } else {
            func_0206574c(arg0 + 0x38, 0, -2);
        }
        var_id = var_sb + 0x295;
        if (var_sb == 2 && var_r8 == 0) {
            var_id = 0x299;
        }
        var_r7 = func_02065be8(arg0 + 0x38, var_r7, 0x80, (var_sb + 1) * 0x28, game_text_decode_string(var_id), 1);
        var_sb += 1;
    } while (var_sb < 4);
}
