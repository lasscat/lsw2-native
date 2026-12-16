/* Converted from lsw2-cpp (func_02072f94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02072f94 (120 bytes).
 * Names and types are inferred from the binary.
 */
void func_02072f94(void) {
    ds_ptr field;
    ds_ptr obj;
    ds_ptr vtbl;
    ds_ptr slot;
    if (DS_GLOBAL(s32, data_021092f4) == 0) {
        field = DS_FIELD_R(ds_ptr, DS_ADDR(data_02104d20), 4);
        if (field != 0) {
            DS_FIELD_W(s32, field, 8, (s32) (DS_FIELD_R(s32, field, 8) & ~1));
        }
        return;
    }
    obj = DS_GLOBAL(ds_ptr, data_0210b348);
    vtbl = DS_FIELD_R(ds_ptr, obj, 0);
    slot = DS_FIELD_R(ds_ptr, vtbl, 0x60);
    game_sprite_set_frame(DS_FIELD_R(ds_ptr, DS_ADDR(data_02104d20), 4), DS_ICALL(slot, u32 (*)(ds_ptr), obj));
    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02104d20), 4), 8, (s32) (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02104d20), 4), 8) | 1));
}
