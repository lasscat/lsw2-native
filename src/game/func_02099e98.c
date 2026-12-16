/* Converted from lsw2-cpp (func_02099e98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    s16 a;
    s16 b;} Pair;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;} Desc;

typedef struct {
    u32 a;
    u32 b;} Out;

/* One-word aggregate passed by value as func_0201ad50's 4th and 5th arguments
 * (20.12 fixed-point values here; their exact role is not established). */
typedef struct {
    s32 v;} UnkVal;

typedef struct {
    u8 x;
    u8 y;} BytePos;

typedef struct {
    u16 h[3];} Text3;

typedef struct {
    u8 pad00[0x08];
    s32 f08;} Flag;

typedef struct {
    u8 pad00[0x08];
    HalfWord f08;
    u8 pad0a[0x0e];} Entry18;

typedef struct {
    u8 pad00[0x28];
    u8 f28[8];
    u8 f30[8];
    u8 f38[0x2c];
    ds_ptr f64;
    ds_ptr f68[4];
    ds_ptr f78;
    u8 f7c[4];
    u8 f80;
    u8 pad81[3];
    ds_ptr f84[4];
    ds_ptr f94[4];
    s32 fa4;
    u8 pada8[4];
    ds_ptr fac[4];
    u16 fbc;
    u16 fbe;
    u8 padc0[9];
    u8 fc9[4];
    u8 fcd[4];
    u8 padd1[0x13];
    s32 fe4;
    s32 fe8;
    s32 fec;} Obj;

typedef struct {
    u8 pad00[0x4c];
    ds_ptr f4c[4];} PlayerTab;

enum {
    SLOT_COUNT = 4,
    FX_SHIFT   = 12,  /* 20.12 fixed point */
};

/* Screen setup with four per-slot rows: resets the buffer in DS_GLOBAL(s32, data_02101b98),
 * clears the fields at 0xbc/0xbe/0xe8 and sets 0xec to 2, then sets up the
 * sprite at 0x28 (resource 0x47 or 0x46 chosen by the mode word at +0x34 of
 * the record pointed to by DS_ADDR(data_02106d90)+0xad0; 0xe4 records which) and the
 * sprite at 0x30 (resource 0x45) plus the sub-object at 0x38. It then creates
 * the func_0201ad50 objects: one at 0x64, one at 0x78, and per slot one at
 * 0x68 (skipped for the slot in DS_ADDR(data_021027f8)+0x2a), one at 0x94 (only when
 * DS_GLOBAL(PlayerTab, data_0210930c) has an entry for the slot; its table entry in DS_ADDR(data_020ef57c) is
 * picked by that entry's byte at 0x6bb) and one at 0x84; finally four objects
 * at 0xac positioned from DS_ADDR(data_020f7700), each with bit 0 of +0x08 cleared.
 * Roles of the flag fields and of func_02055ba4/func_02055b24 are unknown. */
void func_02099e98(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc((u32) sizeof(Out));
    ds_ptr out2_va = ds_stack_alloc((u32) sizeof(Out));
    ds_ptr out3_va = ds_stack_alloc((u32) sizeof(Out));
    ds_ptr pair_va = ds_stack_alloc((u32) sizeof(Pair));
    UnkVal p3_1;
    UnkVal p4_1;
    UnkVal p3_2;
    UnkVal p4_2;
    UnkVal p3_3;
    UnkVal p4_3;
    UnkVal p3_4;
    UnkVal p4_4;
    UnkVal p3_5;
    UnkVal p4_5;
    UnkVal p3_6;
    UnkVal p4_6;
    u8 kind;
    ds_ptr player;
    u8 slot;
    s32 j;
    ds_ptr f28_va = (ds_ptr) ((u32) self_va + 0x28u);
    ds_ptr f30_va = (ds_ptr) ((u32) self_va + 0x30u);
    ds_ptr f38_va = (ds_ptr) ((u32) self_va + 0x38u);
    ds_ptr rec_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad0u);

    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    self->fbc = 0;
    self->fbe = 0;
    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        func_02072f30((ds_ptr) 1, 0xa4, 0x9c, 0u);
        if (DS_FIELD_R(u8, rec_va, 0x50u) == 0) {
            func_0209bb34(rec_va);
        }
    }
    self->fe8 = 0;
    self->fec = 2;
    func_020534f4(f28_va, 1, 0, DS_PTR(u16, DS_ADDR(data_020f76e4))[1]);
    switch (DS_FIELD_R(s32, rec_va, 0x34u)) {
        case 0:
        case 2: {
            DS_PTR(Pair, pair_va)->a = 0;
            DS_PTR(Pair, pair_va)->b = 0;
            func_02054c80(out_va, f28_va, 0x47, 0, 0, 0, 0, 0x100, pair_va, 0);
            self->fe4 = 1;
            break;
        }
        case 1:
        case 3:
        case 4: {
            DS_PTR(Pair, pair_va)->a = 0;
            DS_PTR(Pair, pair_va)->b = 0;
            func_02054c80(out2_va, f28_va, 0x46, 0, 0, 0, 0, 0x100, pair_va, 0);
            self->fe4 = 0;
            break;
        }
        default:
            break;
    }
    func_020534f4(f30_va, 1, 1, DS_PTR(u16, DS_ADDR(data_020f76e4))[0]);
    DS_PTR(Pair, pair_va)->a = 0;
    DS_PTR(Pair, pair_va)->b = 0;
    func_02054c80(out3_va, f30_va, 0x45, 0, 0, 0, 0, 0x100, pair_va, 0);
    func_0206d6cc(f38_va);
    func_0206d7fc(f38_va, 1);
    func_020559f0();
    func_02055b24((s32) DS_PTR(u16, DS_ADDR(data_020ffa28))[DS_PTR(u8, DS_ADDR(data_021027f8))[0x2au]],
                  0x80, 0x40, 0xb0, 1);
    self->fa4 = func_02053b14(f30_va);

    p4_1.v = 0x4c000;
    p3_1.v = 0xac000;
    func_0201ad50((ds_ptr) ((u32) self_va + 0x64u), 1,
                  DS_ADDR(data_020f76f4) + 6u, p3_1.v, p4_1.v, 0,
                  (ds_ptr) DS_GLOBAL(s32, data_027e02a4));
    self->f80 = 0;
    p4_2.v    = 0;
    p3_2.v    = 0;
    func_0201ad50((ds_ptr) ((u32) self_va + 0x78u), 3,
                  DS_ADDR(data_020f76e8), p3_2.v, p4_2.v, 1,
                  (ds_ptr) DS_GLOBAL(s32, data_027e02a4));
    game_sprite_set_frame((ds_ptr) ((u32) self_va + 0x78u), 4);

    p3_5.v = 0x8000;
    for (slot = 0; slot < SLOT_COUNT; slot++) {
        self->f7c[slot] = 0;
        self->fc9[slot] = slot;
        self->fcd[slot] = 0;
        if (slot == DS_PTR(u8, DS_ADDR(data_021027f8))[0x2au]) {
            self->f68[slot] = 0;
        } else {
            p4_3.v = 0;
            p3_3.v = 0;
            func_0201ad50((ds_ptr) ((u32) self_va + 0x68u + ((u32) slot << 2)),
                          2, DS_ADDR(data_020f76f4), p3_3.v, p4_3.v, 1,
                          (ds_ptr) DS_GLOBAL(s32, data_027e02a4));
            game_sprite_set_frame(self->f68[slot], 4);
        }
        game_state_push_slot(0);
        kind   = 0;
        player = DS_PTR(PlayerTab, DS_ADDR(data_0210930c))->f4c[slot];
        if (player != 0u) {
            kind = DS_FIELD_R(u8, player, 0x6bbu);
        }
        game_state_pop_slot();
        if (player != 0u) {
            p3_4.v = 0x8000;
            p4_4.v = (s32) (((u32) slot * 0x30u + 8u) << FX_SHIFT);
            func_0201ad50((ds_ptr) ((u32) self_va + 0x94u + ((u32) slot << 2)),
                          (s32) slot + 8,
                          DS_ADDR(data_020ef57c) + (u32) kind * (u32) sizeof(Entry18) + 8u,
                          p3_4.v, p4_4.v, 0, (ds_ptr) DS_GLOBAL(s32, data_027e02a4));
        } else {
            self->f94[slot] = 0;
        }
        if (slot < 2) {
            func_02055ba4(0xf52, (s32) slot << 5, (s32) ((slot + 4) << 4), 0x10, 1);
        } else {
            func_02055ba4(0xf52, (s32) ((slot + 1) << 5), (s32) ((slot + 4) << 4), 0x10, 1);
        }
        p4_5.v = (s32) (((u32) slot * 0x30u + 8u) << FX_SHIFT);
        func_0201ad50((ds_ptr) ((u32) self_va + 0x84u + ((u32) slot << 2)),
                      (s32) slot + 4, DS_ADDR(data_020f76e8) + 6u,
                      p3_5.v, p4_5.v, 1, (ds_ptr) 1);
    }

    for (j = 0; j < SLOT_COUNT; j++) {
        p4_6.v = (s32) ((u32) DS_PTR(BytePos, DS_ADDR(data_020f7700))[j].y << FX_SHIFT);
        p3_6.v = (s32) ((u32) DS_PTR(BytePos, DS_ADDR(data_020f7700))[j].x << FX_SHIFT);
        func_0201ad50((ds_ptr) ((u32) self_va + 0xacu + ((u32) j << 2)),
                      (s32) j + 12, DS_ADDR(data_020f7708) + (u32) j * (u32) sizeof(Text3),
                      p3_6.v, p4_6.v, 0, (ds_ptr) 1);
        DS_PTR(Flag, self->fac[j])->f08 &= ~1;
    }
    ds_stack_restore(mark);
}
