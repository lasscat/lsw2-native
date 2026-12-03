/* Converted from lsw2-cpp (func_02083a5c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable stays in the ROM data.
/* Lowered decl-only C++ vtable class TileEntry to DS_VCALL */

// Non-polymorphic owner: an inline array of entries at offset 0,
// a byte count at 0x50 and a pointer to a second array at 0x54.
class TileMapList {
public:
    ds_ptr items[20]; // 0x00
    u8 count;             // 0x50
    ds_ptr *list2;    // 0x54
};

void func_02083a5c(ds_ptr self_va) {
    TileMapList *self = (self_va != 0u) ? DS_PTR(TileMapList, self_va) : NULL;
    for (s32 i = 0; i < self->count; i++) {
        ds_ptr e = self->items[i];
        if (e != 0) {
            DS_VCALL(e, 0x04u, void (*)(ds_ptr), e);
        }
        self->items[i] = 0;
    }
    self->count = 0;
    u32 *a      = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68);
    u32 *b      = DS_FIELD_R(ds_ptr, a, 0x38c);
    u32 *c      = DS_FIELD_R(ds_ptr, b, 0x4);
    u16 n       = DS_FIELD_R(u16, c, 64);
    for (s32 i = 0; i < n; i++) {
        ds_ptr e = self->list2[i];
        if (e != 0) {
            func_0205e860((s32) e);
        }
        self->list2[i] = 0;
    }
    if (self->list2 != 0) {
        func_0205e860((s32) self->list2);
    }
    self->list2 = 0;
}
