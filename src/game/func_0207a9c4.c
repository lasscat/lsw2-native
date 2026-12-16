/* Converted from lsw2-cpp (func_0207a9c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;} Byte4;

typedef struct {
    s16 f00;
    s16 f02;} ShortPair;

typedef struct {
    u8 f00[8];} Byte8;

enum {
    LIST_SLOTS        = 5,    /* row objects allocated and laid out by func_0207b540 */
    VISIBLE_ROWS      = 4,    /* rows filled by func_0207b420; first_visible is clamped to count - 4 */
    ENTRY_COUNT_FULL  = 0x1d, /* table length when flag bit 10 of DS_GLOBAL(Global, data_02104d90) is set */
    ENTRY_COUNT_BASIC = 0xc,
    F0C_OFF           = 0xc,  /* ARM r4 + 12: func_02067bc0 / func_02067be4 context */
    ENTRY_STRIDE      = 8,    /* ARM lsl #3: 8-byte Entry */
    SLOT_STRIDE       = 4,    /* ARM lsl #2: word slots */
    ID_STRIDE         = 2,    /* ARM lsl #1: u16 ids in data_020ee670 */
    F48_OFF           = 0x48, /* ARM str r8, [r0, #72]: f48[j] word slots */
};

/* 8-byte table entry; kind selects which flag set of DS_GLOBAL(Global, data_02104d90) gates it, arg is the bit. */
typedef struct {
    u8 kind;
    u8 arg;
    u8 pad02[6];} Entry;

typedef struct {
    u8 pad00[8];
    u32 flags;} Sprite;

typedef struct {
    ds_ptr vtable;
    ds_ptr owner;
    u16 f08;
    u8 pad0A[2];
    u8 f0C[8];
    ds_ptr f14;
    ds_ptr f18;
    ds_ptr slots[LIST_SLOTS]; /* drawn rows, see func_0207b420/func_0207b540 */
    s32 first_visible;         /* index of the first entry shown */
    s32 scroll;
    s32 f38;
    s32 f3C;
    s32 entry_count;
    ds_ptr entries; /* entries that passed the filter */
    s32 f48[2];} Obj;

typedef struct {
    u8 pad00[0x50];
    u8 f50;} Global;

/* Constructor-style init of a scrolling list object (called from func_02087844 after a func_0205e80c
 * allocation). Stores the base then the final type word at +0, owner and the two handles passed by the
 * caller, picks the 29- or 12-entry table depending on flag bit 10 of DS_GLOBAL(Global, data_02104d90), keeps only the
 * entries whose flag bit is set (kind 0 always; 1/2 test the entry's arg bit in two flag sets; 3/4 test
 * fixed bits 11/10), clamps first_visible (read from byte +0x50 of DS_GLOBAL(Global, data_02104d90)) so four rows stay filled,
 * allocates the five row objects, fills and lays out the visible rows, then sets up two
 * func_02054c80 items (ids from DS_ADDR(data_020ee670)) and refreshes them via func_0207b5dc. */
ds_ptr func_0207a9c4(ds_ptr self_va, ds_ptr owner, ds_ptr arg2, ds_ptr arg3) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr mark;
    ds_ptr out_va;
    ds_ptr pair_va;
    ds_ptr f0c_va;
    ds_ptr tab_va;
    ds_ptr p;
    s32 n;
    s32 i;

    /* out/pair are local buffers whose DS addresses are passed to func_02054c80. */
    mark    = ds_stack_mark();
    out_va  = ds_stack_alloc((u32)sizeof(Byte8));
    pair_va = ds_stack_alloc((u32)sizeof(ShortPair));
    f0c_va  = (ds_ptr)((u32)self_va + F0C_OFF);

    self->vtable = DS_ADDR(data_020fe77c);
    self->owner  = owner;
    self->f08    = 0;
    self->vtable = DS_ADDR(data_020ff050);
    func_02067bc0(f0c_va);
    self->f14           = arg2;
    self->f18           = arg3;
    self->first_visible = 0;
    self->scroll        = 0;
    self->f38           = -1;
    self->f3C           = 0;
    self->entry_count   = 0;
    self->entries       = 0;

    if (game_save_has_flag(DS_ADDR(data_02104d90), 10) != 0) {
        n      = ENTRY_COUNT_FULL;
        tab_va = DS_ADDR(data_020ee704);
    } else {
        n      = ENTRY_COUNT_BASIC;
        tab_va = DS_ADDR(data_020ee6a4);
    }
    self->entries = func_0205e818((u32)n * SLOT_STRIDE, 3, 4);
    for (i = 0; i < n; i++) {
        u32 off = (u32)i * ENTRY_STRIDE;
        u8 kind = DS_FIELD_R(u8, tab_va, off);
        u8 arg  = DS_FIELD_R(u8, tab_va, off + 1u);
        ds_ptr entry_va = (ds_ptr)((u32)tab_va + off);

        switch (kind) {
            case 2:
                if (func_020865dc(DS_ADDR(data_02104d90), arg) != 0) {
                    DS_FIELD_W(ds_ptr, self->entries, (u32)self->entry_count++ * SLOT_STRIDE, entry_va);
                }
                break;
            case 1:
                if (func_02086630(DS_ADDR(data_02104d90), arg) != 0) {
                    DS_FIELD_W(ds_ptr, self->entries, (u32)self->entry_count++ * SLOT_STRIDE, entry_va);
                }
                break;
            case 3:
                if (func_0208671c(DS_ADDR(data_02104d90), 11) != 0) {
                    DS_FIELD_W(ds_ptr, self->entries, (u32)self->entry_count++ * SLOT_STRIDE, entry_va);
                }
                break;
            case 4:
                if (func_0208671c(DS_ADDR(data_02104d90), 10) != 0) {
                    DS_FIELD_W(ds_ptr, self->entries, (u32)self->entry_count++ * SLOT_STRIDE, entry_va);
                }
                break;
            default:
                DS_FIELD_W(ds_ptr, self->entries, (u32)self->entry_count++ * SLOT_STRIDE, entry_va);
                break;
        }
    }

    self->first_visible = DS_GLOBAL(Global, data_02104d90).f50;
    if (self->entry_count < VISIBLE_ROWS) {
        self->first_visible = 0;
    } else if (self->first_visible + VISIBLE_ROWS > self->entry_count) {
        self->first_visible = self->entry_count - VISIBLE_ROWS;
    }

    func_020536a8(self->f14, 1);
    func_0206574c(self->f18, 9, -2);
    func_02065be8(self->f18, 0x31, 0x80, 0x22, game_text_decode_string(0x3b), 1);
    func_02067be4(f0c_va, 1, 0, 0xd8, 0x3a, 0x28, 0x75);
    func_020540b4(DS_ADDR(data_02101b98), 0x2f, 0x3f);

    for (i = 0; i < LIST_SLOTS; i++) {
        p = func_0205e80c(0x80, 0, 4);
        if (p != 0) {
            p = func_0201abbc(p, 1);
        }
        self->slots[i] = p;
        DS_FIELD_W(u32, p, 8, DS_FIELD_R(u32, p, 8) & ~1u);
        func_02060cd0(self->slots[i], (u32)((u32)i + 4u), 1);
    }

    for (i = 0; i < VISIBLE_ROWS; i++) {
        func_0207b420(self_va, self->first_visible + i);
    }
    func_0207b540(self_va);

    {
        s32 j;

        DS_FIELD_W(s16, pair_va, 0, 0);
        DS_FIELD_W(s16, pair_va, 2, 0);
        for (j = 0; j < 2; j++) {
            /* ARM: add r0, r4, r9, lsl #2 ; str r8, [r0, #72] -- word stride 4 at +0x48. */
            DS_FIELD_W(s32, self_va, (u32)j * SLOT_STRIDE + (u32)F48_OFF, 0);
            func_02054c80(out_va, self->f14,
                          (u32)DS_FIELD_R(u16, DS_ADDR(data_020ee670), (u32)j * ID_STRIDE),
                          2, (u32)(1 + j * 0x18), 0x40, 0, 0x10, pair_va, 0);
        }
    }

    func_0207b5dc(self_va, 0, 0);
    func_0207b5dc(self_va, 1, 0);
    ds_stack_restore(mark);
    return self_va;
}
