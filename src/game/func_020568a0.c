/* Converted from lsw2-cpp (func_020568a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: the virtual observed at vtable slot 0x04.
// Declarations only: the original vtable stays in the ROM data.
/* Lowered decl-only C++ vtable class Cls568 to DS_VCALL */

// Raw view of the object header: the vptr lives at offset 0.
typedef struct Cls568Header {
    ds_ptr vptr;} Cls568Header;

// The class vtable of this object type; it stays in the ROM data.

void func_020568a0(s32 arg0, ds_ptr arg1) {
    ds_ptr obj;

    obj = (ds_ptr) func_02067080(arg0, arg1[0], arg1[1]);
    if (obj == 0) {
        return;
    }
    obj = (ds_ptr) func_0205e80c(0x10, 3, 4);
    if (obj != 0) {
        ((Cls568Header *) obj)->vptr = (void *) DS_ADDR(data_020ff278);
    }
    DS_VCALL(obj, 0x04u, void (*)(ds_ptr), obj);
    DS_FIELD_W(u32, obj, 0x4, arg1[0]);
    DS_FIELD_W(u32, obj, 0x8, arg1[1]);
    DS_FIELD_W(u16, obj, 0xc, arg1[2]);
    DS_FIELD_W(u16, obj, 0xe, arg1[3]);
    func_0207f56c(DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad8), obj);
}
