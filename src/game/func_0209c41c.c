/* Converted from lsw2-cpp (func_0209c41c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entry9C41C to DS_VCALL */

class Subject9C41C {
public:
    u8 unknown00[0x2c];
    u8 unknown2c[0x64];
    ds_ptr slots[4];  // Offset 0x90.
    ds_ptr slots2[4]; // Offset 0xa0.
    u8 unknownb0[4];
    ds_ptr extra; // Offset 0xb4.
};

void func_0209c41c(ds_ptr self) {
    func_0205365c(&self->unknown2c[0], 0);
    for (u8 i = 0; i < 4; i++) {
        if (self->slots[i] != 0) {
            DS_VCALL(self->slots[i], 0x04u, void (*)(ds_ptr), self->slots[i]);
        }
        self->slots[i] = 0;
        if (self->slots2[i] != 0) {
            DS_VCALL(self->slots2[i], 0x04u, void (*)(ds_ptr), self->slots2[i]);
        }
        self->slots2[i] = 0;
    }
    if (self->extra != 0) {
        DS_VCALL(self->extra, 0x04u, void (*)(ds_ptr), self->extra);
    }
    self->extra = 0;
}
