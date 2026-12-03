/* Converted from lsw2-cpp (func_02054194) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    unsigned short x;
    unsigned short y;} PackedCoordinates;

typedef struct {
    s32 x;
    s32 y;} FixedCoordinates;

s32 func_02054194(ds_ptr source, s32 flag) {
    FixedCoordinates c;
    s32 x;
    s32 y;
    s32 r;

    func_02054178(&c, source);
    x = c.x >> 12;
    y = c.y >> 12;
    r = x * y;
    if (flag == 0) {
        r *= 2;
    }
    return (r + 3) & ~3;
}
