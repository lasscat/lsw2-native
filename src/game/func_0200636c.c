/* Converted from lsw2-cpp (func_0200636c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// The dispatched virtual lives in a sub-object at offset 0xd4 of the object.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Sub636C to DS_VCALL */
typedef struct Sub636C {
    ds_ptr vtable;
} Sub636C;

// Table of type descriptors: 8-byte records starting at DS_ADDR(data_020eb7b8).
typedef struct Desc636C {
    u32 base;
    u16 unk04;
    u16 count;
} Desc636C;

typedef struct Part636C {
    u8 pad00[0x80];
    u16 field80;
} Part636C;

typedef struct Obj636C {
    u8 pad00[0xd4];
    Sub636C sub;
    u8 pad0d8[0x28];
    Part636C part;
    u8 pad182[0x571];
    u8 field6f3;
} Obj636C;

DS_STATIC_ASSERT(sizeof(Desc636C) == 8, "descriptor stride");
DS_STATIC_ASSERT(offsetof(Obj636C, sub) == 0xd4, "virtual receiver");
DS_STATIC_ASSERT(offsetof(Obj636C, part) + offsetof(Part636C, field80) == 0x180, "part field");
DS_STATIC_ASSERT(offsetof(Obj636C, field6f3) == 0x6f3, "condition byte");

void func_0200636c(ds_ptr obj_va) {
    Obj636C *obj = (obj_va != 0u) ? DS_PTR(Obj636C, obj_va) : NULL;
    if (obj->field6f3 != 0) {
        u16 v = obj->part.field80;
        if (v != 5 && v != 0xc) {
            ds_ptr rec_va = DS_ADDR(data_020eb7b8) + (u32)v * sizeof(Desc636C);
            u32 rec = (u32)func_02010c0c(rec_va, 0x78);
            ds_ptr sub_va = obj_va + 0xd4u;
            DS_VCALL(sub_va, 0x08u, void (*)(ds_ptr, u32, u32, u32, u32), sub_va, rec, 0u, 1u, 0u);
        }
    }
}
