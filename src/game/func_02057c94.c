/* Converted from lsw2-cpp (func_02057c94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The setter family takes the value in a small struct by value; mwcc keeps the
   struct in a stack temp and reloads it through its address when passing it. */
typedef struct {
    s32 v;} UnkVal;

void func_02057c94(s32 arg0, ds_ptr arg1_va) {
    u16 *arg1 = (arg1_va != 0u) ? DS_PTR(u16, arg1_va) : NULL;
    UnkVal sp0;

    sp0.v = (s32) (*arg1) << 0xC;
    func_020a98e4(game_camera_get(), sp0.v);
}
