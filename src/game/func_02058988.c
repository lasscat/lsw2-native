/* Converted from lsw2-cpp (func_02058988) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The setter takes a small struct by value; mwcc keeps the struct in a stack
   temp and reloads it through the outgoing argument area. */
typedef struct {
    u16 v;} UnkVal;

void func_02058988(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    UnkVal sp0;

    sp0.v = (u16) ((arg1[0] << 16) / 360);
    func_020a9890(game_camera_get(), sp0.v);
}
