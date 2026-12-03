/* Converted from lsw2-cpp (func_0208f14c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Entry {
    u8 data[10];} Entry;

typedef struct EntryList {
    ds_ptr entries;
    u16 id;
    u16 count;} EntryList;

// Partial interfaces: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtables remain in the ROM data.
typedef struct Sub {
    ds_ptr vtable;
    u8 fd8[4];
    ds_ptr res;
    s32 fe0;} Sub;

typedef struct Obj {
    u8 pad0[0x8];
    u32 flags;
    u8 pad1[0xd4 - 0xc];
    Sub sub;
    u8 pad2[0x186 - 0xe4];
    u16 f186;
    u8 pad3[0x1a8 - 0x188];
    u16 f1a8;} Obj;

typedef struct Self {
    ds_ptr obj;
    u8 pad[0x1c];
    u8 f20;
    u8 f21;} Self;

typedef struct Cfg {
    u8 pad[0x24];
    s32 pos[3];
    s32 scale[3];
    u16 rot[3];
    u16 pad42;
    u8 f44;
    u8 f45;} Cfg;

typedef struct Handler {
    ds_ptr vtable;
    u8 pad[0x34];} Handler;

static inline void *res_get(u8 *res) {
    return res + *(s32 *)(res + *(u16 *)(res + 0xe) + 0xc);
}

void func_0208f14c(ds_ptr self_va, ds_ptr list_va, s32 arg2, s32 arg3, u32 arg4) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    EntryList *list = (list_va != 0u) ? DS_PTR(EntryList, list_va) : NULL;
    Obj *obj;
    u32 i;
    Entry *entry;

    obj = (Obj *)func_0205e80c(0x1bc, 0, 4);
    if (obj != 0) {
        Cfg cfg;
        cfg.pos[0] = 0;
        cfg.pos[1] = 0;
        cfg.pos[2] = 0;
        cfg.scale[0] = 0x1000;
        cfg.scale[1] = 0x1000;
        cfg.scale[2] = 0x1000;
        cfg.rot[0] = 0;
        cfg.rot[1] = 0;
        cfg.rot[2] = 0;
        cfg.f44 = 1;
        cfg.f45 = 1;
        obj = func_0200ff50(obj, 0x40, 0x276, 0, &cfg);
    }
    self->obj = obj;
    func_020100ec(obj, list, 0x276);

    if (arg2 != 0xffff && func_020867ec(DS_ADDR(data_02104d90), 3) == 0) {
        if (self->obj->sub.fe0 == 0) {
            func_020ab238(self->obj->sub.fd8, arg2);
            self->f20 = 1;
        }
    } else {
        self->f20 = 0;
    }

    if (list->count != 0) {
        self->obj->f1a8 |= 0x40;
        entry = list->entries;
        for (i = 0; i < list->count; i++) {
            self->obj->sub.add(entry, 1, 1, 0);
            entry++;
        }
    }

    func_020c6240(res_get(self->obj->sub.res), 1, 0x3f000000);
    func_020c6240(res_get(self->obj->sub.res), 1, 0x8000);

    switch (list->id) {
    case 0x6e:
    case 0x78:
    case 0x7f:
    case 0x143:
    case 0x5e2:
    case 0x5ea:
    case 0x5f1:
    case 0x5fb:
    case 0x605:
    case 0x60a:
    case 0x643:
    case 0x81f:
    case 0x825:
    case 0x862:
    case 0x867:
    case 0xa6d:
    case 0xa7b:
    case 0xacd:
    case 0xba6:
    case 0xea1:
    case 0xea7:
    case 0xeaf:
    case 0x1063:
    case 0x108d:
    case 0x1099:
    case 0x109e:
    case 0x10a4:
    case 0x10aa:
    case 0x11e8:
    case 0x11f1:
    case 0x11fa:
    case 0x1200:
    case 0x1205:
    case 0x12fa:
        self->f21 = 1;
        break;
    case 0x85d:
        self->f21 = 1;
    default:
        func_020c62dc(res_get(self->obj->sub.res), 1);
        break;
    }

    self->obj->f186 &= ~2;
    ((ds_ptr)(DS_ADDR(data_021019f4) + DS_GLOBAL(s32, data_027e02a4) * 0x38))->apply(self->obj);
    func_02001990(self->obj, 0);
    self->obj->flags &= ~1;
    self->obj->flags |= 0x200000;
    func_0208f60c(self);
    if (self->f21 != 0) {
        return;
    }
    func_0208f730(self, arg3, arg4);
}
