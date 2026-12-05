/* Converted from lsw2-cpp (func_0208d244) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class C8D244Object to DS_VCALL */

typedef struct C8D244Node {
    ds_ptr data;
    ds_ptr next;} C8D244Node;

void func_0208d244(ds_ptr obj) {
    if (DS_FIELD_R(u8, obj, 0x38) == 0) {
        return;
    }
    ds_ptr node = DS_FIELD_R(ds_ptr, obj, 0x4);
    while (node != 0) {
        func_0205e84c(DS_FIELD_R(ds_ptr, node, 0x0));
        node = DS_FIELD_R(ds_ptr, node, 0x4);
    }
    DS_VCALL(obj, 0x18u, void (*)(ds_ptr), obj);
    DS_FIELD_W(u8, obj, 0x38, 0);
}
