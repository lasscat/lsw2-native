/* Converted from lsw2-cpp (func_020b070c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Slot {
    u8 data[0x340];
    u8 count;
    u8 pad[3];} Slot;

typedef struct Obj {
    u8 pad[0x70];
    Slot a[3];
    Slot b[4];} Obj;

struct Src;
typedef struct SrcVtbl {
    u32 *(*get)(struct Src *, s32);} SrcVtbl;
typedef struct Src {
    ds_ptr vtbl;} Src;

void func_020b070c(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    s32 n;
    u8 i;
    u8 j;
    u32 *buf;
    u32 *src;
    u8 len;

    if (DS_GLOBAL(ds_ptr, data_021092f4) == 0) {
        return;
    }
    n = func_020ad1f0(DS_GLOBAL(ds_ptr, data_021092f4)->vtbl->get(DS_GLOBAL(ds_ptr, data_021092f4), 0));
    for (i = 0; i < n; i++) {
        j = 0;
        if (DS_GLOBAL(ds_ptr, data_021092f4) == 0) {
            return;
        }
        while (1) {
            buf = DS_GLOBAL(ds_ptr, data_021092f4)->vtbl->get(DS_GLOBAL(ds_ptr, data_021092f4), i);
            len = ((u8 *) buf)[j * 4];
            if (len == 0 || j >= 24) {
                break;
            }
            src = &buf[j];
            j += len;
            func_0205e6e0(&self->b[i].data[self->b[i].count * 4], src, len * 4);
            self->b[i].count += len;
        }
    }
}
