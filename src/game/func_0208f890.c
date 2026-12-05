/* Converted from lsw2-cpp (func_0208f890) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Obj {
    void (**vtbl)(struct Obj *);} Obj;

typedef struct Alloc {
    void (**vtbl)(struct Alloc *, Obj *);
    u8 pad[0x34];} Alloc;

typedef struct Slot {
    ds_ptr obj;
    u8 pad04[0x1C];
    u8 owned;
    u8 pad21[3];} Slot;

typedef struct Holder {
    Slot slots[25];
    ds_ptr p384;
    ds_ptr p388;
    ds_ptr p38c;
    u8 pad390[0x38];
    u32 count;
    s32 mask;
    u8 pad3d0[0x479 - 0x3d0];
    u8 index;} Holder;

ds_ptr func_0208f890(ds_ptr self_va) {
    u8 owned;
    u32 i;
    u32 j;
    ds_ptr s;
    u32 id;
    ds_ptr p;
    ds_ptr o;
    ds_ptr t;

    for (i = 0; i < DS_FIELD_R(u32, self_va, 0x3c8); i++) {
        o = DS_FIELD_R(ds_ptr, self_va + (u32)i * 0x24, 0);
        if (o != 0) {
            t = DS_ADDR(data_021019f4) +
                (u32)DS_GLOBAL(s32, data_027e02a4) * 0x38;
            DS_VCALL(t, 0x8, void (*)(ds_ptr, ds_ptr), t, o);
        }
    }
    DS_FIELD_W(s32, self_va, 0x3cc, -1);
    func_02090228(self_va);
    id = func_02093ffc(DS_FIELD_R(u8, self_va, 0x479));
    j = 0;
    if (j < DS_FIELD_R(u32, self_va, 0x3c8)) {
        s = self_va;
        do {
            o = DS_FIELD_R(ds_ptr, s, 0);
            owned = DS_FIELD_R(u8, s, 0x20);
            if (o != 0) {
                DS_VCALL(o, 0x4, void (*)(ds_ptr), o);
            }
            DS_FIELD_W(ds_ptr, s, 0, 0);
            if (id != 0xffff && owned != 0) {
                func_0205ab6c(id);
            }
            j++;
            s += 0x24;
        } while (j < DS_FIELD_R(u32, self_va, 0x3c8));
    }
    p = DS_FIELD_R(ds_ptr, self_va, 0x388);
    if (p != 0) {
        func_0204c864(p);
        func_0205e84c(p);
    }
    DS_FIELD_W(ds_ptr, self_va, 0x388, 0);
    p = DS_FIELD_R(ds_ptr, self_va, 0x384);
    if (p != 0) {
        func_0204c864(p);
        func_0205e84c(p);
    }
    DS_FIELD_W(ds_ptr, self_va, 0x384, 0);
    p = DS_FIELD_R(ds_ptr, self_va, 0x38c);
    if (p != 0) {
        func_02066db8(p);
        func_0205e84c(p);
    }
    DS_FIELD_W(ds_ptr, self_va, 0x38c, 0);
    func_0205ab6c(func_02093f58(DS_FIELD_R(u8, self_va, 0x479)));
    DS_FIELD_W(u8, self_va, 0x479, 0x4a);
    G3X_SetFog(0, 0, 2, 0);
    func_0205d72c(self_va + 0x390);
    return self_va;
}
