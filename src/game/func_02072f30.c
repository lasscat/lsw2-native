/* Converted from lsw2-cpp (func_02072f30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_02072f30 - if the word at DS_GLOBAL(s32, data_02104d20) + 4 is still zero, sets up
 * the object at DS_GLOBAL(s32, data_02104d24) through func_0201ad50 with resource
 * DS_GLOBAL(s32, data_020edfe8).  The two integer arguments are converted to 20.12 fixed
 * point and passed as func_0201ad50's two by-value word aggregates;
 * blockArg is forwarded to func_0201abbc when func_0201ad50 allocates its
 * 0x80 byte block.  If the slot at DS_GLOBAL(s32, data_02104d20) + 4 is set, nothing is done.
 */
typedef struct {
    s32 v;} UnkVal;

enum {
    FX32_SHIFT = 12,
};

void func_02072f30(ds_ptr blockArg, s32 first, s32 second, ds_ptr entry) {
    UnkVal firstFx;
    UnkVal secondFx;
    if (DS_FIELD_R(ds_ptr, DS_ADDR(data_02104d20), 4) != 0) {
        return;
    }
    secondFx.v = second << FX32_SHIFT;
    firstFx.v  = first << FX32_SHIFT;
    func_0201ad50(DS_ADDR(data_02104d24), entry, DS_ADDR(data_020edfe8), firstFx.v, secondFx.v, 0, blockArg);
}
