/* Converted from lsw2-cpp (func_020bb964) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef s32 fx32;

typedef struct {
    s32 hours;
    s32 minutes;
    s32 seconds;} TimeStruct;

void func_020bb964(ds_ptr out_va, ds_ptr in_va) {
    TimeStruct *out = (out_va != 0u) ? DS_PTR(TimeStruct, out_va) : NULL;
    s32 *in = (in_va != 0u) ? DS_PTR(s32, in_va) : NULL;
    TimeStruct t;
    s32 v = *in;
    fx32 secs;
    fx32 rem;

    if (v < 0) {
        secs = func_020c93c8(v + 0x80000000, 86400);
    } else {
        secs = func_020c93c8(v + 0x2D7F, 86400);
    }
    rem       = func_020c93c8(secs, 3600);
    t.hours   = secs / 3600;
    t.minutes = rem / 60;
    t.seconds = func_020c93c8(rem, 60);
    *out      = t;
}
