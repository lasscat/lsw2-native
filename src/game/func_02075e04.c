/* Converted from lsw2-cpp (func_02075e04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: the sub-object type only needs the virtual that is
// observed at vtable slot 0x04.
/* Lowered decl-only C++ vtable class SubObject to DS_VCALL */

// Raw view of the owning object: vptr at 0x0, four sub-object pointers at 0xc.
typedef struct Object {
    ds_ptr vptr;
    u32 pad[2];
    ds_ptr subs[4];} Object;

// The class vtable of this object type; it stays in the ROM data.

ds_ptr func_02075e04(ds_ptr obj) {
    int i;
    DS_FIELD_W(ds_ptr, obj, 0x00, DS_ADDR(data_020fed00));
    for (i = 0; i < 4; i++) {
        ds_ptr sub = DS_FIELD_R(ds_ptr, obj, 0x0cu + (u32) i * 4u);
        if (sub != 0u) {
            DS_VCALL(sub, 0x04u, void (*)(ds_ptr), sub);
        }
        DS_FIELD_W(ds_ptr, obj, 0x0cu + (u32) i * 4u, 0u);
    }
    func_0205e84c(obj);
    return obj;
}
