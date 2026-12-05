/* Converted from lsw2-cpp (func_020aaa48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Caaa48Node {
    ds_ptr data;
    ds_ptr next;} Caaa48Node;

/* The sub-object is embedded at offset 0x394 of the enclosing object; its
 * vtable pointer is at +0 of the sub-object and its chain at +4 (= outer 0x398).
 * The virtual at vtable byte offset 0x18 takes the sub-object as its only arg. */
typedef struct Caaa48Sub {
    ds_ptr vtable;
    ds_ptr chain;} Caaa48Sub;

void func_020aaa48(ds_ptr obj_va) {
    ds_ptr sub_va = obj_va + 0x394u;
    ds_ptr node   = DS_FIELD_R(ds_ptr, obj_va, 0x398);

    while (node != 0u) {
        ds_ptr data = DS_FIELD_R(ds_ptr, node, 0);
        if (data != 0u) {
            func_0205e84c((s32) data);
        }
        node = DS_FIELD_R(ds_ptr, node, 4);
    }
    DS_VCALL(sub_va, 0x18, void (*)(ds_ptr), sub_va);
}
