/* Converted from lsw2-cpp (func_0202db94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Looks up the world object nearest to the given position.
 * Fifth argument is passed on the stack by the original code. */

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct SearchResult {
    ds_ptr object;
    s32 distance;} SearchResult;

s32 func_0202db94(ds_ptr pos, ds_ptr offset) {
    struct SearchResult result;

    pos->y += 0x2000;
    offset->y += 0x2000;

    func_0204f9bc(&result, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x384), pos, offset, 0);

    return result.distance >= 0x2000;
}
