/* Converted from lsw2-cpp (func_0207f56c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// The dispatched virtual lives in a second base sub-object at offset 0x08,
// so the call needs the adjusted "this" (obj + 8) and the base vtable.
// Declarations only: the original vtables remain in the ROM data.
typedef struct Entity7FBaseA {
    ds_ptr vtable;
    int field04;} Entity7FBaseA;

/* Lowered decl-only C++ vtable class Entity7FBaseB to DS_VCALL */

class Entity7F : public Entity7FBaseA, public Entity7FBaseB {};

void func_0207f56c(ds_ptr obj_va, ds_ptr arg) {
    Entity7F *obj = (obj_va != 0u) ? DS_PTR(Entity7F, obj_va) : NULL;
    obj->unknown08(arg);
}
