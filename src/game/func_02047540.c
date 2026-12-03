/* Converted from lsw2-cpp (func_02047540) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Obj to DS_VCALL */

typedef struct Entry {
    u8 b;
    u8 pad[0x23];} Entry;

struct Fx {
    u16 v;
    Fx() {}
    Fx(u16 x) :
        v(x) {}
    Fx operator+(Fx o) const {
        return Fx(v + o.v);
    }
};

// Returns through a hidden result pointer (r0): the matched body of
// func_0204a5bc writes *arg0. The user constructor makes Fx non-POD, which
// selects that convention.

static inline void update_value(ds_ptr p, Fx v) {
    if (DS_FIELD_R(u16, p, 0xca) != v.v) {
        DS_FIELD_W(u16, p, 0xca, v.v);
        DS_FIELD_W(u8, p, 0xd0, 1);
    }
}
static inline void set_target(ds_ptr p, Fx v) {
    DS_FIELD_W(u16, p, 0x6b4, v.v);
}

// arg1 != 0: sets counter +0x17 to 3, flag +0x19 to 1 and the owner timer
// +0x6c1 to 0. Otherwise ticks +0x6c1 down; while +0x17 is non-zero and
// (+0x19 or owner +0x5d2 bit 0x800) is set, a running +0x6c1 sets +0x19,
// else: if func_0204a590 yields a value at owner +0x5ce (its byte +0xd set;
// it then copies its halfword +0xe over the +0xca default in a), stores a plus
// func_0204a5bc(+0x5ce) at owner +0x6b4 and +0xca (marking +0xd0 when +0xca
// changes); calls virtual slot 0x24 (0x48, 0, 1, 0) and func_02005854
// (2nd/5th args 0, 4th 5, as func_0207fc34.c does); clears
// +0x19, decrements +0x17 and reloads +0x6c1 with 4, or with the owner's
// DS_ADDR(data_020f6bc0) row (index +0x6c3) when +0x17 reaches 0. Owner = arg0 +0x4;
// every call sets owner +0x8 bit 0x200.
void func_02047540(ds_ptr arg0, s32 arg1) {
    ds_ptr p = DS_FIELD_R(ds_ptr, arg0, 4);
    Fx a;
    Fx s;
    DS_FIELD_R(u32, p, 8) |= 0x200;
    if (arg1 != 0) {
        DS_FIELD_W(u8, arg0, 0x17, 3);
        DS_FIELD_W(u8, arg0, 0x19, 1);
        DS_FIELD_W(u8, p, 0x6c1, 0);
        return;
    }
    if (DS_FIELD_R(u8, p, 0x6c1) != 0) {
        DS_FIELD_R(u8, p, 0x6c1) -= 1;
    }
    if (DS_FIELD_R(u8, arg0, 0x17) == 0) {
        return;
    }
    if (DS_FIELD_R(u8, arg0, 0x19) == 0) {
        if ((DS_FIELD_R(u16, p, 0x5d2) & 0x800) == 0) {
            return;
        }
    }
    if (DS_FIELD_R(u8, p, 0x6c1) != 0) {
        DS_FIELD_W(u8, arg0, 0x19, 1);
        return;
    }
    a.v = DS_FIELD_R(u16, p, 0xca);
    if (func_0204a590((s8 *) p + 0x5ce, &a.v) != 0) {
        s = func_0204a5bc((s8 *) p + 0x5ce) + a;
        set_target(p, s);
        update_value(p, s);
    }
    DS_VCALL(p, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), p, 0x48, 0, 1, 0);
    func_02005854(p, 0, 0, 5, NULL);
    DS_FIELD_W(u8, arg0, 0x19, 0);
    DS_FIELD_R(u8, arg0, 0x17) -= 1;
    if (DS_FIELD_R(u8, arg0, 0x17) != 0) {
        DS_FIELD_W(u8, p, 0x6c1, 4);
        return;
    }
    DS_FIELD_W(u8, p, 0x6c1, DS_ADDR(data_020f6bc0)[DS_FIELD_R(u8, p, 0x6c3)].b);
}
