/* Converted from lsw2-cpp (func_020907d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 count;
    u8 pad4;
    u8 flag5;
    u8 flag6;
    u8 flag7;} Entry;

typedef struct {
    u8 pad[0x28];
    u32 val;} Ctl;

typedef struct {
    u32 pad0;
    ds_ptr ctl;} Holder;

typedef struct {
    u8 pad[0x38c];
    ds_ptr holder;
    u8 pad2[0x3e8 - 0x38c - 4];
    Entry entry[1];} Obj;

void func_020907d4(ds_ptr self_va, s32 idx) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    Entry *e = &self->entry[idx];
    if (++e->count == 0) {
        if (e->flag6 != 0) {
            func_0206763c(DS_FIELD_R(ds_ptr, self->holder, 0x4) + 0x28u, e->flag6);
        }
        if (e->flag7 != 0) {
            func_020675d8(DS_FIELD_R(ds_ptr, self->holder, 0x4) + 0x28u, e->flag7);
        }
    }
    if (e->flag5 != 0) {
        func_020675d8(DS_FIELD_R(ds_ptr, self->holder, 0x4) + 0x28u, e->flag5);
    }
}
