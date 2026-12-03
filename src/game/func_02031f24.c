/* Converted from lsw2-cpp (func_02031f24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Result of the virtual call; the non-trivial copy constructor makes the
// compiler return this class type through an invisible reference (r0).
class AnalyzeResult {
public:
    s32 value;
    AnalyzeResult(const AnalyzeResult &other);
};

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class AnalyzeEntity to DS_VCALL */

// The constructed object; the vtable pointer is written directly.
typedef struct ConstructedObject {
    ds_ptr vptr; // 0x00.
    ds_ptr field04; // 0x04.
    u8 pad08[4];   // 0x08..0x0b.
    u8 field0c;    // 0x0c.
    u8 field0d;    // 0x0d.
    u8 pad0e[2];   // 0x0e..0x0f.
    ds_ptr field10; // 0x10.
    ds_ptr field14; // 0x14.
    s32 field18;   // 0x18.
    u16 field1c;   // 0x1c.
    u16 field1e;   // 0x1e.
    u16 field20;   // 0x20.} ConstructedObject;

ds_ptr func_02031f24(ds_ptr self_va, ds_ptr a1, s32 a2, ds_ptr a3, s32 a4, s32 a5, u16 a6, ...) {
    ConstructedObject *self = (self_va != 0u) ? DS_PTR(ConstructedObject, self_va) : NULL;
    self->vptr           = DS_ADDR(data_020fdbc4);
    self->field04        = a1;
    self->field0c        = 0;
    self->field0d        = 0;
    self->vptr           = DS_ADDR(data_020fddcc);
    self->field10        = (void *) a2;
    self->field14        = *(void **) &a3;
    self->field18        = 0;
    self->field1c        = a6;
    self->field1e        = (u16) a4;
    self->field20        = (u16) a5;
    AnalyzeResult result = ((ds_ptr) self->field04)->unknown3c(self->field20);
    self->field18        = result.value;
    return self;
}
