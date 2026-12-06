/* Converted from lsw2-cpp (func_02034c68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} Ang;

typedef struct {
    Ang v;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;} Key;

typedef struct {
    u8 pad0[0xb0];
    u8 fb0[0x1a];
    u16 fca;
    u8 pad_cc[0x6b0 - 0xcc];
    ds_ptr f6b0;} Target;

typedef struct {
    u8 pad0[4];
    ds_ptr f4;
    u8 pad8[0x16];
    u8 f1e;} Obj;

enum {
    ANG_60_DEG    = 0x2aaa, /* 0x10000 = full turn */
    JITTER_10_DEG = 1820,
    F1E_BIT1      = 2,
};

static inline Ang ang_make(u16 v) {
    Ang a;
    a.v = v;
    return a;
}

static inline u16 ang_get(Ang a) {
    return a.v;
}

static inline u16 ang_val(const Ang *p) {
    return ang_get(*p);
}

static inline Ang ang_add(u16 base, const Ang *d) {
    Ang a;
    a.v = base + ang_val(d);
    return a;
}

static inline u16 ang_to(ds_ptr target_va, ds_ptr pos_va, ds_ptr out_va) {
    func_0201807c((s32) out_va, (s32) target_va, pos_va, 0);
    return DS_FIELD_R(u16, out_va, 0);
}

static inline u16 ang_jitter(ds_ptr f4_va) {
    Ang a;
    a.v = DS_FIELD_R(u16, f4_va, 0xca) +
          (u16) func_02062a7c(-JITTER_10_DEG, JITTER_10_DEG);
    return ang_val(&a);
}

/*
 * func_0203180c is tried first (args 3, 0x96, 0, angles 0 and 60 deg); a
 * nonzero result goes to func_02035720, then func_020357c8, and we return.
 * Otherwise func_02034978 runs; if f1e bit 1 is set, func_02030038 runs and we
 * return. Else three keys are initialised and an angle h is chosen: from
 * func_0201807c(f4, f4->f6b0 + 4) when f6b0 is set and
 * func_020835fc(f6b0, f4->fb0) returns 0, else f4->fca plus
 * func_02062a7c(-1820, 1820) (about +-10 deg). Keys built from h, from f4 and
 * from DS_ADDR(data_020ed284)[6..7] are merged, and func_02030540 gets the merged key's
 * f2 byte and f4->fca plus its angle.
 */
void func_02034c68(ds_ptr this_va) {
    ds_ptr mark;
    ds_ptr keys_va;
    ds_ptr k3a_va;
    ds_ptr k34_va;
    ds_ptr k2e_va;
    ds_ptr k28_va;
    ds_ptr k22_va;
    ds_ptr k1c_va;
    ds_ptr w_va;
    ds_ptr out_va;
    ds_ptr f4_va;
    u16 h;
    s32 r;

    r = func_0203180c(this_va, 3, 0x96, 0,
                      ang_get(ang_make(0)), ang_get(ang_make(ANG_60_DEG)));
    if (r != 0) {
        func_02035720(this_va, r);
        func_020357c8(this_va);
        return;
    }
    func_02034978(this_va);
    if ((DS_FIELD_R(u8, this_va, 0x1e) & F1E_BIT1) != 0) {
        func_02030038(this_va);
        return;
    }
    mark    = ds_stack_mark();
    keys_va = ds_stack_alloc((u32) sizeof(Key) * 2u);
    k34_va  = keys_va;
    k3a_va  = keys_va + (u32) sizeof(Key);
    k2e_va  = ds_stack_alloc((u32) sizeof(Key));
    k28_va = ds_stack_alloc((u32) sizeof(Key));
    k22_va = ds_stack_alloc((u32) sizeof(Key));
    k1c_va = ds_stack_alloc((u32) sizeof(Key));
    w_va   = ds_stack_alloc(2u);
    out_va = ds_stack_alloc(2u);

    DS_FIELD_W(u8, w_va, 1, DS_FIELD_R(u8, DS_ADDR(data_020ed284), 7));
    DS_FIELD_W(u8, w_va, 0, DS_FIELD_R(u8, DS_ADDR(data_020ed284), 6));
    func_0202732c(k34_va);
    func_0202732c(k3a_va);
    func_0202732c(k2e_va);
    f4_va = DS_FIELD_R(ds_ptr, this_va, 4);
    {
        ds_ptr f6b0 = DS_FIELD_R(ds_ptr, f4_va, 0x6b0);

        if (f6b0 != 0 && func_020835fc(f6b0, f4_va + 0xb0u) == 0) {
            h = ang_to(f4_va, f6b0 + 4u, out_va);
        } else {
            h = ang_jitter(f4_va);
        }
    }
    func_02027470(k28_va, f4_va, h);
    func_02027348(k34_va, k28_va);
    func_020278ac(k22_va, f4_va);
    func_02027348(k3a_va, k22_va);
    func_02027388(k1c_va, k34_va, w_va, 2u);
    func_02027348(k2e_va, k1c_va);
    func_02030540(this_va, (u32) DS_FIELD_R(u8, k2e_va, 2),
                  ang_get(ang_add(DS_FIELD_R(u16, f4_va, 0xca),
                                  DS_PTR(Ang, k2e_va))));
    ds_stack_restore(mark);
}
