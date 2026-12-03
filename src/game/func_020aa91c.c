/* Converted from lsw2-cpp (func_020aa91c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// The three words copied from the argument block.
typedef struct FieldsAA91C {
    ds_ptr f00;
    ds_ptr f04;
    ds_ptr f08;} FieldsAA91C;

// The object this function creates.
typedef struct NewAA91C {
    ds_ptr self; // 0x00: points at the field block below.
    FieldsAA91C fields; // 0x04.
    ds_ptr f10;
    ds_ptr f14;
    ds_ptr f18;
    ds_ptr f1c;
    ds_ptr f20;
    s32 type; // 0x24.
    u8 flag28; // 0x28.
    u8 flag29; // 0x29.} NewAA91C;

struct ObjAA91C;

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class SubAA91C to DS_VCALL */

typedef struct ObjAA91C {
    u8 pad000[0x300];
    u16 pad300[0x4a];
    SubAA91C sub; // 0x394.} ObjAA91C;

ds_ptr func_020aa91c(ds_ptr obj, ds_ptr args_va, s32 type, s32 index, u8 a, u8 b) {
    FieldsAA91C *args = (args_va != 0u) ? DS_PTR(FieldsAA91C, args_va) : NULL;
    NewAA91C *p = (NewAA91C *) func_0205e824(0x2c);
    if (p != 0) {
        p->fields.f00 = 0;
        p->fields.f04 = 0;
        p->fields.f08 = 0;
        p->f10        = 0;
        p->f14        = 0;
        p->f18        = 0;
        p->f1c        = 0;
        p->f20        = 0;
        p->flag28     = 0xff;
        p->flag29     = 0;
    }
    p->f1c = 0;
    if ((type == 0 || type == 6) && DS_FIELD_R(u16, obj, 0x3a0) == 0) {
        p->f1c = DS_ADDR(data_020ffbd4)[index];
    }
    p->f20 = DS_ADDR(data_020ffbd4)[index];
    if (&p->fields != args) {
        p->fields.f00 = args->f00;
        p->fields.f04 = args->f04;
        p->fields.f08 = args->f08;
    }
    p->self   = &p->fields;
    p->type   = type;
    p->flag28 = a;
    p->flag29 = b;
    obj->sub.unknown08(p);
    return p;
}
