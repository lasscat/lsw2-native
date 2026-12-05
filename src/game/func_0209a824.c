/* Converted from lsw2-cpp (func_0209a824) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209a824 (596 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct Flag {
    u8 pad00[0x08];
    s32 f08;} Flag;

typedef struct Desc {
    u8 a;
    u8 b;
    u8 c;
    u8 d;} Desc;

typedef union {
    Desc fields;
    s32 packed;} DescU;

typedef struct Pair {
    s16 a;
    s16 b;} Pair;

typedef struct Out {
    u32 a;
    u32 b;} Out;

typedef struct Obj {
    u8 pad00[0x30];
    u8 f30[0x34];
    ds_ptr f64;
    ds_ptr f68[4];
    ds_ptr f78;
    u8 f7c[4];
    u8 f80;
    u8 pad81[0x2b];
    ds_ptr fac[4];
    u8 padbc[0x2c];
    s32 fe8;} Obj;

void func_0209a824(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr mark;
    ds_ptr out_va;
    ds_ptr pair_va;
    Pair *pair;
    DescU desc;
    Flag *p;
    Flag *q;
    u8 i;

    mark   = ds_stack_mark();
    out_va  = ds_stack_alloc(sizeof(Out));
    pair_va = ds_stack_alloc(sizeof(Pair));
    pair    = DS_PTR(Pair, pair_va);

    if (self->fe8 == 0) {
        desc.fields.a = 0;
        desc.fields.b = 0;
        desc.fields.c = 0;
        desc.fields.d = 0;
        pair->a = 0;
        pair->b = 0;
        func_02054c80(out_va, self_va + 0x30, 0x45, 0, 0, 0x10, 0x10, 0x100, pair_va, desc.packed);
        func_02055b24(DS_FIELD_R(u16, DS_ADDR(data_020ffa28), (u32) DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a) << 1), 0x80, 0x40, 0xb0, 1);
        p = DS_PTR(Flag, self->f64);
        if (self->f64 != 0u) {
            p->f08 |= 1;
        }
        for (i = 0; i < 4; i++) {
            p = DS_PTR(Flag, self->f68[i]);
            if (self->f68[i] != 0u) {
                if (self->f7c[i] != 0) {
                    p->f08 |= 1;
                } else {
                    p->f08 &= ~1;
                }
            }
        }
        p = DS_PTR(Flag, self->f78);
        if (self->f80 != 0) {
            p->f08 |= 1;
        } else {
            p->f08 &= ~1;
        }
        for (i = 0; i < 4; i++) {
            p = DS_PTR(Flag, self->fac[i]);
            if (self->fac[i] != 0u) {
                p->f08 &= ~1;
            }
        }
    } else if (self->fe8 == 1) {
        func_0209adb4(self_va, 0, 0x120, 0x68, 0x10, 0x88, 0x78);
        p = DS_PTR(Flag, self->f64);
        if (self->f64 != 0u) {
            p->f08 &= ~1;
        }
        for (i = 0; i < 4; i++) {
            if (self->f68[i] != 0u) {
                q = DS_PTR(Flag, self->f68[i]);
                self->f7c[i] = (q->f08 & 1) == 1;
                q->f08 &= ~1;
            }
        }
        q = DS_PTR(Flag, self->f78);
        self->f80 = (q->f08 & 1) == 1;
        q->f08 &= ~1;
        for (i = 0; i < 4; i++) {
            p = DS_PTR(Flag, self->fac[i]);
            if (self->fac[i] != 0u) {
                p->f08 |= 1;
            }
        }
    }
    ds_stack_restore(mark);
}
