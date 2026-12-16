/* Converted from lsw2-cpp (func_02087390) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    HalfWord a;
    HalfWord b;} HalfPair;

typedef struct {
    s16 f00;
    s16 f02;} ShortPair;

typedef struct {
    u8 f00[8];} Byte8;

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    u8 pad00[8];
    u32 flags;
    u8 pad0c[0xc];
    u8 b18;
    u8 b19;} Sprite;

typedef struct {
    u8 pad00[0x28];
    u8 f28[8];
    u8 f30[8];
    u8 f38[0x30];
    u8 f68[0x30];
    u8 f98[0x2c];
    ds_ptr fc4;
    u8 fc8;
    u8 fc9;
    u8 fca;
    u8 pad_cb[5];
    ds_ptr fd0;
    ds_ptr fd4;
    s32 fd8;
    s32 fdc;
    s32 fe0;
    u8 pad_e4[4];
    u8 fe8[4];} Obj;

static inline void sprite_set_flag(ds_ptr s_va, s32 on) {
    /* ARM: ldr r0,[r1,#8]; orr/bic #1; str r0,[r1,#8] -- flags word at +8. */
    if (on) {
        DS_FIELD_W(u32, s_va, 8u, DS_FIELD_R(u32, s_va, 8u) | 1u);
    } else {
        DS_FIELD_W(u32, s_va, 8u, DS_FIELD_R(u32, s_va, 8u) & ~1u);
    }
}

/* Set-up method of the type 0x30 object (its vtable is data_020ff414; the
 * constructor is func_020872b4).  Steps:
 *  - resets DS_GLOBAL(s32, data_02101b98) (func_02053ee8 / func_02053f44 with 0x1000);
 *  - reads a byte from DS_GLOBAL(s32, data_0210930c) via func_020917b4: fc8 is set when
 *    func_02093fa8 maps it to 1 or 2, fca when it lies in 9..14;
 *  - initialises the records at +0x30 and +0x28 with the two halfwords of
 *    DS_GLOBAL(HalfPair, data_020f0248) (second halfword for +0x30, first for +0x28), the
 *    component at +0x98, and the blocks at +0x38 / +0x68 bound to +0x28;
 *  - creates the two objects stored at +0xD0 and +0xD4 through func_0201ad50
 *    (strings at DS_ADDR(data_020f024c) and DS_ADDR(data_020f024c) + 6), sets their bytes
 *    0x18/0x19 to 3, bit 3 of their word at +8, and bit 0 from fca (and, for
 *    +0xD4, from func_0208c77c);
 *  - allocates a 0x38-byte object (func_0205e80c) built by func_020682c4 and
 *    stores it (or NULL) at +0xC4, then calls func_02072f30 / func_02072f94. */
void func_02087390(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    /* Literal ARM add-immediates: add r4,#0x28 / #0x30 / #0x38 / #0x68 /
     * #0x98 / #0xe8 / #0xd0 / #0xd4. Field offsets are from ARM, not C layout. */
    ds_ptr f28_va = self_va + 0x28u;
    ds_ptr f30_va = self_va + 0x30u;
    ds_ptr f38_va = self_va + 0x38u;
    ds_ptr f68_va = self_va + 0x68u;
    ds_ptr f98_va = self_va + 0x98u;
    ds_ptr fe8_va = self_va + 0xe8u;
    ds_ptr mark;
    ds_ptr out_va;
    ds_ptr pair_va;
    ShortPair *pair;
    s32 bytes;
    UnkVal x1;
    UnkVal y1;
    UnkVal x2;
    UnkVal y2;
    HalfPair ids;
    u8 kind;
    ds_ptr p;
    Sprite *s;

    mark    = ds_stack_mark();
    out_va  = ds_stack_alloc((u32)sizeof(Byte8));
    pair_va = ds_stack_alloc((u32)sizeof(ShortPair));
    pair    = DS_PTR(ShortPair, pair_va);

    ids.b = DS_GLOBAL(HalfPair, data_020f0248).b;
    ids.a = DS_GLOBAL(HalfPair, data_020f0248).a;
    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    kind = game_world_get_level_id(DS_ADDR(data_0210930c));
    if (func_02093fa8(kind) == 1 || func_02093fa8(kind) == 2) {
        self->fc8 = 1;
    }
    if (kind >= 9 && kind <= 14) {
        self->fca = 1;
    }
    func_020534f4(f30_va, 1, 0, ids.b.v);
    func_02053c98((s32) f30_va, 0, 0);
    func_0208830c(fe8_va, f30_va, 0x5a);
    /* ARM stm/str at sp+0..sp+0x20: fourth byte slot is zero. */
    bytes = 0;
    pair->f00  = 0;
    pair->f02  = 0;
    func_02054c80(out_va, f30_va, 0xb05u, 0u, 1u, 0u, 0u, 0x30u, pair_va, bytes);
    self->fd8 = func_02053b14(f30_va);
    func_0206d6cc(f98_va);
    func_0206d7fc(f98_va, 1);
    func_020534f4(f28_va, 1, 3, ids.a.v);
    func_0205365c(f28_va, 0);
    func_020536a8(f28_va, 0);
    func_02065600(f38_va, 2);
    func_02065658(f38_va, f28_va);
    func_0206574c(f38_va, 0, 0);
    func_02065600(f68_va, 4);
    func_02065658(f68_va, f28_va);
    func_0206574c(f68_va, 0, 0);
    func_02088198(self_va);
    func_02055a18(0x8f9, 4, 3, 3, 6, 0xf);
    self->fe0 = func_02094038(DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x47a));
    self->fdc = game_save_get_level_studs(DS_ADDR(data_02104d94));

    y1.v = 0;
    x1.v = 0x8000;
    func_0201ad50(self_va + 0xd0u, 0u, DS_ADDR(data_020f024c), x1.v, y1.v, 0, 1u);
    s      = DS_PTR(Sprite, self->fd0);
    s->b18 = 3;
    s->b19 = 3;
    DS_PTR(Sprite, self->fd0)->flags |= 8u;
    s = DS_PTR(Sprite, self->fd0);
    if (self->fca == 0) {
        s->flags |= 1u;
    } else {
        s->flags &= ~1u;
    }

    y2.v = 0x8000;
    x2.v = 0xa0000;
    func_0201ad50(self_va + 0xd4u, 1u, DS_ADDR(data_020f024c) + 6u, x2.v, y2.v, 0, 1u);
    DS_PTR(Sprite, self->fd4)->flags |= 8u;
    s      = DS_PTR(Sprite, self->fd4);
    s->b18 = 3;
    s->b19 = 3;
    if (self->fca == 0) {
        s32 on = func_0208c77c(DS_ADDR(data_02104dc4), DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x47a));
        sprite_set_flag(self->fd4, on);
        func_02087ce4(self_va, 5, 1);
        func_02087e14(self_va);
    } else {
        sprite_set_flag(self->fd4, 0);
    }
    func_0208837c(fe8_va, 1, self->fc8);
    p = func_0205e80c(0x38u, 3u, 4);
    if (p != 0u) {
        p = func_020682c4(p, (s32) self_va, (s32) f28_va, (s32) f68_va, -1, -1, self->fc8);
    }
    self->fc4 = p;
    func_02072f30(1u, 0x80, 6, 2u);
    func_02072f94();
    ds_stack_restore(mark);
}
