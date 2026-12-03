/* Converted from lsw2-cpp (func_0202c118) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtables remain in the ROM data.

// The object reached through field18; it owns a byte of flags at 0x0c.
typedef struct ActorExFlags {
    ds_ptr vtable;
    u8 pad04[8];
    u8 flags;} ActorExFlags;

// Same family as the "Actor" class of func_0202c0cc, but this interface also
// exposes slot 0x38 and the pointer fields at 0x08 and 0x18.
typedef struct ActorEx {
    ds_ptr vtable;
    u8 pad04[4];
    ds_ptr field08;
    u8 pad0c[12];
    ds_ptr field18;} ActorEx;

void func_0202c118(ds_ptr self, ds_ptr a1, ds_ptr a2, ds_ptr a3) {
    u32 *p      = self->field08;
    a1->field08 = (u32 *) a2;
    if (a2 != 0) {
        p = DS_VCALL(self, 0x34u, ds_ptr (*)(ds_ptr, ds_ptr), self, a2);
        if (p != 0) {
            p += 1;
        }
        if (p == 0) {
            p = self->field08;
        }
    }
    if (p != 0) {
        p -= 1;
    }
    DS_VCALL(self, 0x38u, void (*)(ds_ptr, ds_ptr, ds_ptr, ds_ptr), self, a1, p, a3);
    ds_ptr f = self->field18;
    if (f != 0) {
        f->flags &= ~2;
        self->field18->unknown10();
    }
}
