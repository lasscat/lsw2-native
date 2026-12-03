/* Converted from lsw2-cpp (func_0200fb9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} WordArg;

typedef struct Obj {
    u8 pad0[8];
    u32 flags;
    u8 pad1[0x1A8 - 0xC];
    u16 state;} Obj;

typedef struct Node {
    ds_ptr obj;
    ds_ptr next;} Node;

typedef struct {
    u8 pad[4];
    s32 mode;} Ctx;

typedef struct {
    ds_ptr head;
    ds_ptr first;} List;

void func_0200fb9c(ds_ptr arg0_va) {
    List *arg0 = (arg0_va != 0u) ? DS_PTR(List, arg0_va) : NULL;
    Node *node;
    Obj *obj;
    WordArg radius;
    WordArg scale;
    s32 skip;
    s32 mode;

    mode = DS_GLOBAL(ds_ptr, data_02102900) != NULL ? DS_GLOBAL(ds_ptr, data_02102900)->mode : 0;
    if (mode != 4) {
        return;
    }
    node = arg0->first;
    if (node == NULL) {
        return;
    }
    do {
        obj = node->obj;
        if ((obj->flags & 0x304001) == 0x104001) {
            skip = 1;
            if ((obj->state & 8) == 0) {
                radius.v = 0x64000;
                if (func_0200aef8((u8 *) obj + 0xB0, func_020aaea8() + 0x28, radius) != 0) {
                    skip = 0;
                }
            }
            if (skip == 0) {
                scale.v = 0x1000;
                func_0200fc60((u8 *) obj + 0xB0, scale);
            }
        }
        node = node->next;
    } while (node != NULL);
}
