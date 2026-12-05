/* Converted from lsw2-cpp (func_0200c90c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Joint names looked up on the model, in the order of the ROM table at DS_GLOBAL(NameTable, data_020e5ce0).
typedef struct {
    ds_ptr n[10];} NameTable;

typedef struct {
    u8 d[0x33];
    s8 id; // joint index found for the name, -1 when absent
    u8 pad[4];} Blob;

typedef struct {
    u8 base0[0xDC];
    ds_ptr model; // 0xDC: resource block (header + dictionary)
    u8 base1[0x39C - 0xE0];
    Blob blobs[10]; // 0x39C, 0x38 bytes each (zeroed by func_0200c04c)
    u8 count;       // 0x5CC: number of names that were found
} Actor;

// Entry 0 of the resource dictionary: header at p + 8 + ofs, 4-byte entry header, entries `idx` bytes apart.
static inline ds_ptr Lookup(ds_ptr p, s32 idx) {
    ds_ptr t = (u32)p + 8 + DS_FIELD_R(u16, p, 0xe);
    ds_ptr e = t + 4;
    ds_ptr q = (u32)e + (u32)DS_FIELD_R(u16, t, 0) * (u32)idx;
    return (u32)p + DS_FIELD_R(s32, q, 0) + 0x40;
}

void func_0200c90c(ds_ptr self_va) {
    Actor *self = (self_va != 0u) ? DS_PTR(Actor, self_va) : NULL;
    NameTable names = DS_GLOBAL(NameTable, data_020e5ce0);
    u32 i           = 0;
    self->count     = 0;
    goto test;
body: {
    s32 j = i; // signed copy of the counter: the original does not strength-reduce blobs[i]
    s32 r;
    func_0205e624(DS_ADDR(data_021019c4), 0, 17);
    ds_strcpy(DS_ADDR(data_021019c4), names.n[i]);
    r                 = func_020c6458(Lookup(self->model, 0), DS_ADDR(data_021019c4));
    self->blobs[j].id = r;
    if (self->blobs[j].id != -1) {
        self->count++;
    }
    i++;
}
test:
    if (i < 10) {
        goto body;
    }
}
