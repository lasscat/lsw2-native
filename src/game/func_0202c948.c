/* Converted from lsw2-cpp (func_0202c948) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_0202c948 (0x0202c948, 168 bytes)
 *
 * The "other" argument is an ActorState (same partial interface as
 * src/auto/func_0202c698.cpp): the flag byte at 0x0c and the vtable slots
 * up to 0x14.  Only slot 0x0c is dispatched here, and it takes no argument.
 *
 * "self" is an Actor (same partial interface as src/auto/func_0202c0cc.cpp
 * and src/auto/func_0202c638.cpp); only the pointer at 0x20 is read here.
 */

typedef struct Actor {
    ds_ptr vtable;
    u8 field04[52];} Actor;

// Partial interface: only the observed vtable slots are declared.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class ActorState to DS_VCALL */

s32 func_0202c948(ds_ptr self, ds_ptr other) {
    if (DS_FIELD_R(u32, self, 0x20) == 0) {
        return 0;
    }
    u8 f = DS_FIELD_R(u8, other, 0xc);
    if (!(f & 1) && !(f & 2)) {
        func_0202c698(self, other, 1);
        f = DS_FIELD_R(u8, other, 0xc);
        if (!(f & 2)) {
            return 0;
        }
    }
    if (!(f & 1)) {
        DS_VCALL(other, 0x0cu, void (*)(ds_ptr), other);
    }
    if (DS_FIELD_R(u8, other, 0xc) & 1) {
        func_0202c374(self, other);
        func_0202c698(self, other, 0);
        DS_FIELD_W(u8, other, 0xc, DS_FIELD_R(u8, other, 0xc) | 1);
    }
    return (DS_FIELD_R(u8, other, 0xc) & 1) ? 0 : 1;
}
