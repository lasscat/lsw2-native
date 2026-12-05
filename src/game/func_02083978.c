/* Converted from lsw2-cpp (func_02083978) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[5];
    u8 len : 8; /* full-width bitfield; keeps the -8 record step apart from the +5 field offset */
    u8 pad6[2];} Rec;

typedef struct {
    u8 pad0[0x2c];
    ds_ptr recs;
    u8 pad30[0x10];
    u16 count;} Info;

typedef struct {
    u8 pad0[4];
    ds_ptr info;} Holder;

typedef struct {
    u8 pad0[0x38c];
    ds_ptr holder;} Sys;

typedef struct {
    u8 pad0[0x68];
    ds_ptr sys;} Global;

typedef struct {
    u8 pad0[0x54];
    ds_ptr bufs;} Self;

static inline s32 GetLen(u32 id) {
    Global *global = DS_PTR(Global, DS_ADDR(data_0210930c));
    Sys *sys = DS_PTR(Sys, global->sys);
    Holder *holder = DS_PTR(Holder, sys->holder);
    Info *info = DS_PTR(Info, holder->info);
    return id != 0 ? (DS_PTR(Rec, info->recs) + id - 1)->len : 0;
}

enum {
    FILL_BYTE = 0xff
};

/* Builds one byte buffer per record of the current info table (count at
 * info+0x40, 8-byte records at info+0x2c, ids 1-based). self->bufs gets an
 * array of count pointers; each record with a nonzero len gets a len-byte
 * buffer filled with FILL_BYTE, a zero len leaves a NULL entry. A zero count
 * leaves self->bufs NULL. */
void func_02083978(ds_ptr self_va) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    Global *global = DS_PTR(Global, DS_ADDR(data_0210930c));
    Sys *sys = DS_PTR(Sys, global->sys);
    Holder *holder = DS_PTR(Holder, sys->holder);
    Info *info = DS_PTR(Info, holder->info);
    s32 n = info->count;
    s32 i;
    if (n == 0) {
        self->bufs = 0;
        return;
    }
    self->bufs = func_0205e818((u32) n * 4u, 3, 4);
    for (i = 0; i < n; i++) {
        s32 len = GetLen((u32) i + 1u);
        s32 j;
        if (len == 0) {
            DS_FIELD_W(ds_ptr, self->bufs, (u32) i * 4u, 0);
            continue;
        }
        DS_FIELD_W(ds_ptr, self->bufs, (u32) i * 4u,
                   func_0205e818((u32) len, 3, 4));
        for (j = 0; j < len; j++) {
            ds_ptr buf_i = DS_FIELD_R(ds_ptr, self->bufs, (u32) i * 4u);
            DS_FIELD_W(u8, buf_i, (u32) j, FILL_BYTE);
        }
    }
}
