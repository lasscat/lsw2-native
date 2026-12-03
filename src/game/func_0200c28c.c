/* Converted from lsw2-cpp (func_0200c28c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} UnkVal;

void func_0200c28c(ds_ptr arg0, s32 arg1, ...) {
    u32 i;
    u8 *elem;
    u8 *sub;
    s8 idx;
    u32 *node;

    for (i = 0; i < 0xC; i++) {
        elem = arg0 + i * 0x28;
        sub  = elem + 0x100;
        idx  = *(s8 *) (sub + 0xe1);
        node = *(u32 **) (elem + 0x1d0);
        if (node != NULL && idx != -1) {
            u8 *other = arg0 + idx * 0x38;
            if (other[0x3cc] != 0 && elem[0x1df] != 0) {
                func_01ffad38(node, arg1, arg0);
                func_0200c31c((s32) arg0, i);
            }
        }
    }
    func_02010384(arg0, arg1);
}
