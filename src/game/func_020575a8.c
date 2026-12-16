/* Converted from lsw2-cpp (func_020575a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} UnkVal;

void func_020575a8(s32 arg0, ds_ptr arg1_va) {
    s16 *arg1 = (arg1_va != 0u) ? DS_PTR(s16, arg1_va) : NULL;
    UnkVal sp0;

    sp0.v = (u16) ((*arg1 << 16) / 360);
    func_020a2064(game_camera_get(), sp0.v);
}
