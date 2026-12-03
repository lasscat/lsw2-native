/* Converted from lsw2-cpp (func_0200bfec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class EntityBFEC to DS_VCALL */

/* The value argument is passed by value and the callee is variadic, so the
 * compiler keeps it in the register save area and reads it back from there. */
typedef struct {
    s32 v;} UnkVal;

void func_0200bfec(ds_ptr obj, s32 arg1, ...) {
    func_02010384(obj, arg1);
    if (DS_FIELD_R(u8, obj, 0x1d0) == 0) {
        return;
    }
    DS_VCALL(obj, 0x40u, void (*)(ds_ptr, u32), obj, DS_FIELD_R(u32, obj, 0x1cc));
    DS_FIELD_W(u8, obj, 0x1d0, 0);
    DS_FIELD_W(u32, obj, 0x1cc, 0);
}
