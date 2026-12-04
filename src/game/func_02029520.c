/* Converted from lsw2-cpp (func_02029520) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Completes initialization of an embedded state record. Its companion
 * func_02027068 clears the leading word and three nearby flag bytes; this
 * routine clears the remaining words and trailing bytes. Callers use it on
 * sub-blocks within larger objects, at +0x28 and +0x10.
 */
ds_ptr func_02029520(ds_ptr state) {
    func_02027068(state);
    DS_FIELD_W(s32, state, 0x58, 0);
    DS_FIELD_W(s32, state, 0x5C, 0);
    DS_FIELD_W(s32, state, 0x60, 0);
    DS_FIELD_W(s32, state, 0x64, 0);
    DS_FIELD_W(s32, state, 0x68, 0);
    DS_FIELD_W(s32, state, 0x6C, 0);
    DS_FIELD_W(s32, state, 0x70, 0);
    DS_FIELD_W(s32, state, 0x74, 0);
    DS_FIELD_W(s32, state, 0x78, 0);
    DS_FIELD_W(s32, state, 0x7C, 0);
    DS_FIELD_W(s32, state, 0x80, 0);
    DS_FIELD_W(s32, state, 0x84, 0);
    DS_FIELD_W(s32, state, 0x88, 0);
    DS_FIELD_W(s8, state, 0x8C, 0);
    DS_FIELD_W(s8, state, 0x8D, 0);
    DS_FIELD_W(s8, state, 0x8E, 0);
    DS_FIELD_W(s8, state, 0x8F, 0);
    DS_FIELD_W(s8, state, 0x90, 0);
    DS_FIELD_W(s8, state, 0x91, 0);
    DS_FIELD_W(s8, state, 0x92, 0);
    DS_FIELD_W(s8, state, 0x93, 0);
    return state;
}
