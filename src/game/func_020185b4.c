/* Converted from lsw2-cpp (func_020185b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
class MapEntry {
public:
    void *state; // 0x00
    s16 field04; // 0x04
    u8 index;    // 0x06
    u8 field07;  // 0x07
    u8 field08;  // 0x08
};

/* Lowered decl-only C++ vtable class Manager to DS_VCALL */

typedef struct Record {
    u8 field00;
    u8 field01;
    u16 field02;
    u16 field04;} Record;

ds_ptr func_020185b4(ds_ptr self) {
    ds_ptr manager = DS_ADDR(data_02101ae4);
    Record *rec      = DS_ADDR(data_020e5d08)[self->index];
    DS_VCALL(manager, 0x0cu, void (*)(ds_ptr, ds_ptr), manager, self);
    DS_FIELD_R(u32, self->state, 0x384) |= 0x80000000;
    self->state = 0;
    func_0205ab6c(rec->field02);
    return self;
}
