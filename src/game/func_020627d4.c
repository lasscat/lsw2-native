/* Converted from lsw2-cpp (func_020627d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Obj Obj;
typedef void (*ObjFunc)(ds_ptr);

typedef struct Obj {
    ds_ptr vtable;
    u8 flag;} Obj;

typedef struct Node {
    ds_ptr obj;
    ds_ptr next;} Node;

typedef struct Slot {
    ds_ptr unk0;
    ds_ptr head;
    u8 pad[0x30];} Slot;

void func_020627d4(ds_ptr arg0_va, s32 arg1) {
    Slot *arg0 = (arg0_va != 0u) ? DS_PTR(Slot, arg0_va) : NULL;
    ds_ptr node_va = arg0[arg1].head;
    while (node_va != 0u) {
        Node *node = DS_PTR(Node, node_va);
        ds_ptr obj_va = node->obj;
        node_va = node->next;
        if (DS_PTR(Obj, obj_va)->flag) {
            DS_VCALL(obj_va, 0, ObjFunc, obj_va);
        }
    }
}
