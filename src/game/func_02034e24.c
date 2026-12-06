/* Converted from lsw2-cpp (func_02034e24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* A 2 byte aggregate passed by value. mwccarm copies such a struct through
 * the outgoing argument area (below sp), which is the
 * "sub rX, sp, #4 / strh / ldr" sequence of the original code. A plain u16
 * argument is passed in a register without that copy. */
typedef struct {
    u16 v;} H;

/* One key frame of the blend: a 6 byte record (the value plus four weights). */
typedef struct {
    u16 v;
    volatile u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;} Key;

/* The animation object the keys are computed from (its value is published
 * through the word at offset 0xca). */
typedef struct {
    u8 pad[0xca];
    u16 fca;} Target;

typedef struct {
    u8 pad0[4];
    ds_ptr f4;
    u8 pad8[0x10];
    volatile u16 f18;
    u8 pad1a[2];
    u8 f1c;
    u8 f1d;
    u8 f1e;
    u8 pad1f[0x35];
    u16 f54;
    volatile u16 f56;} Obj;

void func_02034e24(ds_ptr this_va) {
    Obj *this = (this_va != 0u) ? DS_PTR(Obj, this_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr keys_va = ds_stack_alloc((u32) sizeof(Key) * 2u);
    ds_ptr k26_va = keys_va;
    ds_ptr k2c_va = keys_va + (u32) sizeof(Key);
    ds_ptr k20_va = ds_stack_alloc(sizeof(Key));
    Key *k20 = DS_PTR(Key, k20_va);
    ds_ptr k1a_va = ds_stack_alloc(sizeof(Key));
    ds_ptr k14_va = ds_stack_alloc(sizeof(Key));
    ds_ptr ke_va = ds_stack_alloc(sizeof(Key));
    ds_ptr w_va = ds_stack_alloc(2u);
    u8 *w = DS_PTR(u8, w_va);
    ds_ptr f4_va;
    volatile H vA, v8, v6, v4, v2, v0;

    func_020344f0(this_va, 0);
    if (this->f1e & 2) {
        func_02030038(this_va);
        ds_stack_restore(mark);
        return;
    }
    this->f56 = this->f56 + 1;
    if (this->f56 >= this->f54) {
        func_0202ff38(this_va);
        this->f56 = 0;
        ds_stack_restore(mark);
        return;
    }
    w[1] = DS_PTR(u8, DS_ADDR(data_020ed284))[3];
    w[0] = DS_PTR(u8, DS_ADDR(data_020ed284))[2];
    func_0202732c(k26_va);
    func_0202732c(k2c_va);
    func_0202732c(k20_va);
    if (this->f1c) {
        v0.v = this->f18;
    } else {
        H t;
        t.v  = this->f18;
        vA.v = 0x8000;
        v8.v = t.v + 0x8000;
        t.v  = v8.v;
        v4.v = 0x8000;
        v0.v = t.v;
    }
    f4_va = DS_FIELD_R(ds_ptr, this_va, 0x4);
    func_02027470(k1a_va, f4_va, v0.v);
    func_02027348(k26_va, k1a_va);
    func_020278ac(k14_va, f4_va);
    func_02027348(k2c_va, k14_va);
    func_02027388(ke_va, k26_va, w_va, 2);
    func_02027348(k20_va, ke_va);
    v2.v = k20->v;
    v6.v = DS_FIELD_R(u16, f4_va, 0xca) + k20->v;
    func_02030540(this_va, k20->f2, v6.v);
    ds_stack_restore(mark);
}
