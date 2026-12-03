/* Converted from lsw2-cpp (func_020338d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020338d4 (188 bytes).
 * Names and types are inferred from the binary.
 */
/* Constructs the case-33 Actor behavior context selected by func_0202e8e4.
 * Besides its nested reset block, it queries the Actor through its dispatch
 * interface with selector 6, retains that result, and seeds a three-word
 * state from a globally referenced address. The query's meaning and the
 * copied words' role are not established by the available callers.
 */
ds_ptr func_020338d4(ds_ptr object, ds_ptr actor) {
    s32 sp0;
    void **temp_r1;
    void *temp_r1_2;

    DS_FIELD_W(ds_ptr, object, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(ds_ptr, object, 4, actor);
    DS_FIELD_W(s8, object, 0xC, 0);
    DS_FIELD_W(s8, object, 0xD, 0);
    DS_FIELD_W(ds_ptr, object, 0, DS_ADDR(data_020fdea4));
    func_02029520(object + 0x10);
    DS_FIELD_W(s32, object, 0xA4, 0);
    DS_FIELD_W(s32, object, 0xA8, 0);
    DS_FIELD_W(s32, object, 0xAC, 0);
    DS_FIELD_W(s32, object, 0xB0, 0);
    DS_FIELD_W(s32, object, 0xB4, 0);
    DS_FIELD_W(s32, object, 0xB8, 0);
    DS_FIELD_W(s32, object, 0xBC, 0);
    temp_r1                        = DS_FIELD_R(ds_ptr, object, 4);
    DS_FIELD_R(ds_ptr, *temp_r1, 0x3C)(&sp0, temp_r1, 6);
    DS_FIELD_W(s32, object, 0xBC, sp0);
    temp_r1_2                      = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4C) + 0xB0;
    if ((object + 0xA4) != temp_r1_2) {
        DS_FIELD_W(s32, object, 0xA4, (s32) DS_FIELD_R(s32, temp_r1_2, 0));
        DS_FIELD_W(s32, object, 0xA8, (s32) DS_FIELD_R(s32, temp_r1_2, 4));
        DS_FIELD_W(s32, object, 0xAC, (s32) DS_FIELD_R(s32, temp_r1_2, 8));
    }
    return object;
}
