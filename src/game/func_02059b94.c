/* Converted from lsw2-cpp (func_02059b94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Event59B94 to DS_VCALL */

// Raw view of the object header: the vptr lives at offset 0.
typedef struct Event59B94Header {
    ds_ptr vptr;} Event59B94Header;

// The class vtable of this object type; it stays in the ROM data.

void func_02059b94(ds_ptr self, ds_ptr event) {
    ds_ptr obj = (ds_ptr)func_0205e80c(16, 3, 4);
    if (obj != 0) {
        ((Event59B94Header *) obj)->vptr = (void *) DS_ADDR(data_020ff28c)[0];
    }
    DS_VCALL(obj, 0x04u, void (*)(ds_ptr), obj);
    DS_FIELD_W(u32, obj, 0x4, event[0]);
    DS_FIELD_W(u32, obj, 0x8, event[1]);
    DS_FIELD_W(u16, obj, 0xc, event[2]);
    DS_FIELD_W(u16, obj, 0xe, event[3]);
    func_0207f56c(*(void **) (DS_ADDR(data_02106d90) + 0xad8), obj);
}
