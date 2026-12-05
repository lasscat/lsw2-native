/* Converted from lsw2-cpp (func_0207f4c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// The sub-object (vtable at +0) is embedded at offset 0x8 of the outer object;
// the chain head is the word at outer offset 0xc. Each chain node is {data,next}.
// Declarations only: the original vtable remains in the ROM data.

void func_0207f4c8(ds_ptr obj_va) {
    ds_ptr node = DS_FIELD_R(ds_ptr, obj_va, 0xc);
    while (node != 0) {
        func_0205e84c((s32)DS_FIELD_R(ds_ptr, node, 0));
        node = DS_FIELD_R(ds_ptr, node, 4);
    }
    {
        ds_ptr sub = (u32)obj_va + 8;
        ds_ptr vtable = DS_FIELD_R(ds_ptr, sub, 0);
        DS_ICALL(DS_FIELD_R(ds_ptr, vtable, 0x18), void (*)(ds_ptr), sub);
    }
}
