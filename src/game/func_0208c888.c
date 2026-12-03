/* Converted from lsw2-cpp (func_0208c888) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x6bb];
    u8 f_6bb;} Ent;

typedef struct {
    u8 pad0[0x4c];
    ds_ptr slots[4];} Globals;

typedef struct {
    u8 pad0[4];
    u16 vals[4];} SlotRow;

typedef struct {
    u8 pad0[4];
    s32 id;} Inner;

typedef struct {
    u8 pad0[4];
    ds_ptr inner;
    u8 pad8[0x68 - 8];
    s32 mode;} Game;

typedef struct {
    u8 pad0[8];
    s32 type;
    s32 f_0c;
    s32 f_10;
    s32 f_14;
    u8 pad18[0x2c - 0x18];
    u8 sub[0xbc - 0x2c];
    u8 f_bc;} Self;

typedef struct {
    u8 pad0[0xc];} Item;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x18];
    void (*fn18)(VObj *, s32);} VTable;
typedef struct VObj {
    ds_ptr vt;} VObj;

static inline s32 game_inner_id(void) {
    Inner *in = DS_GLOBAL(Game, data_02102900).inner;
    return in != NULL ? in->id : 0;
}

/* Reached only through the pointer table data_020ff478.  Runs a long setup
 * sequence over several global subsystems, branching on self->type: resets the
 * four 12-byte entries at DS_ADDR(data_02104d94) when func_02093fd0(self->f_0c) is 0x10,
 * starts func_020ac278 on DS_GLOBAL(s32, data_027e0874) unless DS_GLOBAL(Game, data_02102900) reports 0x1e,
 * calls per-type helpers on DS_GLOBAL(s32, data_02104df4) (types 4, 0xe/0x12, 0xf, 0x10),
 * walks the slot table of DS_GLOBAL(Globals, data_0210930c) (two slots for type 6, four always),
 * then picks func_020aca00 / func_0208d478 arguments from func_020867ec flag
 * queries on DS_GLOBAL(u32, data_02104d90) before the final func_02060158 call. */
void func_0208c888(ds_ptr self_va) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    u32 i;

    func_0207f4c4(DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad8));

    if (func_02093fd0(self->f_0c) == 0x10) {
        for (i = 0; i < 4; i++) {
            func_0208562c(DS_ADDR(data_02104d94)[i]);
        }
        func_0208c628(DS_ADDR(data_02104dc4));
        func_020861bc(DS_ADDR(data_02104d90), 10, 0);
    }
    if (self->type == 5) {
        func_02085948(DS_ADDR(data_02104d90));
    }
    func_0208cfdc();

    if (DS_GLOBAL(Game, data_02102900).mode != 0x1e && game_inner_id() != 0x1e) {
        if (func_02093fd0(self->f_0c) == 0x10) {
            func_020ac278(DS_ADDR(data_027e0874), 6, 0xfa00);
        } else {
            func_020ac278(DS_ADDR(data_027e0874), 1, 0x1d4c0);
        }
    }

    func_02068148(DS_ADDR(data_027e0864));
    func_020b3ab0(DS_ADDR(data_027e0bd0));
    func_02068268(DS_ADDR(data_027e0864), func_02093f80(self->f_0c));
    func_02053f44(DS_ADDR(data_02101b78), 0x100);
    func_02085e74(DS_ADDR(data_02104d90), self->f_0c, self->f_14, self->f_10);
    DS_GLOBAL(s32, data_02101b70) = 0x1000;

    if (self->type == 0xe || self->type == 0x12) {
        func_02089a6c(DS_ADDR(data_02104df4));
    } else if (self->type == 4) {
        func_02089a78(DS_ADDR(data_02104df4));
    }
    func_02090ae8(DS_ADDR(data_0210930c), self->f_0c, self->f_14);
    if (self->type == 0x10) {
        func_02089ba8(DS_ADDR(data_02104df4));
    } else {
        func_02091310(DS_ADDR(data_0210930c), self->f_10);
        DS_GLOBAL(u32, data_02104d90) &= ~1;
    }
    if (func_02093fa8(func_020917b4(DS_ADDR(data_0210930c))) == 1) {
        func_020b9c4c(DS_ADDR(data_0210db30), 1);
    } else {
        func_020b9c4c(DS_ADDR(data_0210db30), 0);
    }
    func_02063b94(DS_ADDR(data_02104434));
    func_020b9c90(DS_ADDR(data_0210db30));

    if ((DS_GLOBAL(u32, data_027e02a8) & 0x40) != 0 && (u32) (self->type - 0xe) <= 1) {
        DS_GLOBAL(ds_ptr, data_021092f4)->vt->fn18(DS_GLOBAL(ds_ptr, data_021092f4), 1);
    }

    /* Type 6: refresh slots 0 and 1 whose row value differs from the slot's
     * own byte at 0x6bb, skipping the value 100. */
    if (self->type == 6) {
        SlotRow *row = DS_ADDR(data_02104388)[DS_FIELD_R(u8, DS_ADDR(data_02104364), 0x4e)];
        for (i = 0; i < 2; i++) {
            Ent *e = DS_GLOBAL(Globals, data_0210930c).slots[i];
            if (e != NULL) {
                u16 v = row->vals[i];
                if (v != 100 && v != e->f_6bb) {
                    func_020917c8(DS_ADDR(data_0210930c), i, v);
                }
            }
        }
    }

    if (self->type == 0x10) {
        func_0208cfb0(DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a));
        func_020a99bc(func_020aaeb4(), 6);
        func_020aaeb4()[0x25c] = 1;
    } else {
        func_0208cfb0(DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a));
    }

    for (i = 0; i < 4; i++) {
        Ent *e = DS_GLOBAL(Globals, data_0210930c).slots[i];
        if (e != NULL && self->f_bc == 0) {
            func_02093690(DS_ADDR(data_0210930c), e);
        }
    }

    if (self->type == 0xe || self->type == 0x12) {
        func_02089c88(DS_ADDR(data_02104df4));
    } else if (self->type == 0xf) {
        func_020897f8(DS_ADDR(data_02104df4));
    } else if (self->type == 4) {
        func_02089e60(DS_ADDR(data_02104df4));
    }

    if (self->type != 0x10 &DS_ADDR(data_02102900).mode != 0x1e && game_inner_id() != 0x1e && func_020867ec(DS_ADDR(data_02104d90), 4) == 0) {
        func_0208aaf0(self->sub);
    } else {
        func_0208bf74(self->sub);
    }

    DS_FIELD_W(u8, DS_ADDR(data_02106d90), 0xba4, func_02093f94(func_020917b4(DS_ADDR(data_0210930c))));

    if (func_020867ec(DS_ADDR(data_02104d90), 4) != 0) {
        func_0206adbc(DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad4));
    }

    if (func_020867ec(DS_ADDR(data_02104d90), 6) != 0) {
        func_020aca00(DS_ADDR(data_027e0874), 0xb);
    } else if (func_020867ec(DS_ADDR(data_02104d90), 2) != 0 || (DS_GLOBAL(u32, data_02104d90) & 2) != 0) {
        func_020aca00(DS_ADDR(data_027e0874), 0xc);
    } else if (func_020867ec(DS_ADDR(data_02104d90), 5) != 0) {
        func_020aca00(DS_ADDR(data_027e0874), 9);
    }

    if (game_inner_id() != 0x1e &DS_ADDR(data_02102900).mode != 0x1e) {
        if (func_020867ec(DS_ADDR(data_02104d90), 7) != 0) {
            func_0208d478(DS_ADDR(data_021093a0), 1);
        } else if (func_020867ec(DS_ADDR(data_02104d90), 8) != 0) {
            func_0208d478(DS_ADDR(data_021093a0), 2);
        } else if (func_020867ec(DS_ADDR(data_02104d90), 5) != 0) {
            func_0208d478(DS_ADDR(data_021093a0), 0);
        }
    }

    func_02060158(DS_ADDR(data_02102900), 1, 0x13, 1, self->f_0c);
}
