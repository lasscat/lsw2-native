/* Converted from lsw2-cpp (func_02057208) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    UnkVal a;
    UnkVal b;} UnkPair;

/*
 * Handler entry in pointer table data_020ed928 (arg0 unused). Copies the two
 * words of *arg1 and hands them by value to func_020a1434, which stores them
 * at +0x2CC/+0x2D0 of the global object returned by func_020aaeb4
 * (&data_02109c88).
 */
void func_02057208(s32 arg0, ds_ptr arg1_va) {
    UnkPair *arg1 = (arg1_va != 0u) ? DS_PTR(UnkPair, arg1_va) : NULL;
    UnkVal a;
    UnkVal b;
    ds_ptr obj;

    b   = arg1->b;
    a   = arg1->a;
    obj = game_camera_get();
    func_020a1434((s32) obj, a.v, b.v);
}
