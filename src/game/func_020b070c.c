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

typedef ds_ptr (*GetFn)(ds_ptr, s32);

void func_020b070c(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    s32 n;
    u8 i;
    u8 j;
    ds_ptr buf;
    ds_ptr src;
    u8 len;
    ds_ptr global;

    global = DS_GLOBAL(ds_ptr, data_021092f4);
    if (global == 0) {
        return;
    }
    n = func_020ad1f0(DS_VCALL(global, 0, GetFn, global, 0));
    for (i = 0; i < n; i++) {
        j = 0;
        if (DS_GLOBAL(ds_ptr, data_021092f4) == 0) {
            return;
        }
        while (1) {
            ds_ptr obj = DS_GLOBAL(ds_ptr, data_021092f4);
            buf = DS_VCALL(obj, 0, GetFn, obj, i);
            len = DS_FIELD_R(u8, buf, (u32)j * 4u);
            if (len == 0 || j >= 24) {
                break;
            }
            src = buf + (u32)j * 4u;
            j = (u8)(j + len);
            func_0205e6e0((s32)ds_host_to_va(&self->b[i].data[self->b[i].count * 4]),
                          (s32)src, (s32)len * 4);
            self->b[i].count += len;
        }
    }
}
