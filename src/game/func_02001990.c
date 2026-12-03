/* Converted from lsw2-cpp (func_02001990) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.

// The object the manager is asked about; only two fields are touched.
typedef struct Owner01990 {
    u32 f00;
    u32 f08;
    u8 pad[0x19c];
    u16 f1a8;} Owner01990;

// The global object table lives in the ROM data: every entry is 0x38 bytes
// long and starts with its vtable pointer, so the two dispatched slots are
// 0x08 and 0x0c of that vtable.
/* Lowered decl-only C++ vtable class Manager01990 to DS_VCALL */

void func_02001990(ds_ptr self, s32 mode) {
    if (mode == 1 && (DS_FIELD_R(u32, self, 8) & 4) != 4) {
        ds_ptr mgr = (ds_ptr)(DS_ADDR(data_02101a64) + DS_GLOBAL(s32, data_027e02a4) * 0x38);
        DS_VCALL(mgr, 0x08u, void (*)(ds_ptr, ds_ptr), mgr, self);
        if (DS_FIELD_R(u32, self, 8) & 0x100000) {
            DS_FIELD_R(u16, self, 0x1a8) |= 0x200;
        }
        DS_FIELD_R(u32, self, 8) |= 4;
    } else if (mode == 0 && (DS_FIELD_R(u32, self, 8) & 4) == 4) {
        ds_ptr mgr = (ds_ptr)(DS_ADDR(data_02101a64) + DS_GLOBAL(s32, data_027e02a4) * 0x38);
        DS_VCALL(mgr, 0x0cu, void (*)(ds_ptr, ds_ptr), mgr, self);
        if (DS_FIELD_R(u32, self, 8) & 0x100000) {
            DS_FIELD_R(u16, self, 0x1a8) |= 0x200;
        }
        DS_FIELD_R(u32, self, 8) &= ~4;
    }
}
